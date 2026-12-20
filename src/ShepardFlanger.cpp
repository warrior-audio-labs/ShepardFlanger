#include "plugin.hpp"
#include <algorithm>
#include <cmath>
#include <array>
#include <vector>

namespace {
static inline float clampf(float x, float lo, float hi) {
	if (!std::isfinite(x)) return lo;
	return std::max(lo, std::min(hi, x));
}
static inline float xfade(float a, float b, float x) { return a + (b - a) * x; }
struct DelayLine {
	std::vector<float> buf;
	int size = 1; int w = 0;
	void init(int n) { size = std::max(1,n); buf.assign(size,0.f); w=0; }
	void push(float x){ if(buf.empty())return; buf[w]=x; w++; if(w>=size) w=0; }
	float read(float delaySamples) const {
		if(buf.empty()) return 0.f;
		float ds = clampf(delaySamples, 0.f, (float)size - 2.f);
		float rp = (float)w - 1.f - ds;
		while (rp < 0.f) rp += (float)size;
		while (rp >= (float)size) rp -= (float)size;
		int i0=(int)std::floor(rp); int i1=i0+1; if(i1>=size) i1=0;
		float f = rp - (float)i0;
		return buf[i0] + (buf[i1]-buf[i0])*f;
	}
};
static inline float shepardGain(float pos) {
	float d = std::fabs(pos - 0.5f) * 2.f;
	return clampf(1.f - d, 0.f, 1.f);
}
}

struct ShepardFlanger : Module {
	enum ParamId {
		DIRECTION_PARAM,
		RATE_PARAM,
		FEEDBACK_PARAM,
		DEPTH_PARAM,
		MIX_PARAM,
		RATE_CV_MODE_PARAM,
		RATE_CV_AMOUNT_PARAM,
		FEEDBACK_CV_MODE_PARAM,
		FEEDBACK_CV_AMOUNT_PARAM,
		MIX_CV_MODE_PARAM,
		MIX_CV_AMOUNT_PARAM,
		PARAMS_LEN
	};
	enum InputId {
		RATE_CV_INPUT,
		FEEDBACK_CV_INPUT,
		MIX_CV_INPUT,
		IN_L_INPUT,
		IN_R_INPUT,
		INPUTS_LEN
	};
	enum OutputId { OUT_L_OUTPUT, OUT_R_OUTPUT, OUTPUTS_LEN };
	enum LightId { LIGHTS_LEN };

	static constexpr int VOICES = 4;
	std::array<DelayLine, VOICES> dlyL;
	std::array<DelayLine, VOICES> dlyR;
	float phase = 0.f;
	float fbL = 0.f, fbR = 0.f;

	ShepardFlanger() {
		config(PARAMS_LEN, INPUTS_LEN, OUTPUTS_LEN, LIGHTS_LEN);
		configSwitch(DIRECTION_PARAM, 0.f, 1.f, 0.f, "Direction", {"Up", "Down"});
		configParam(RATE_PARAM, 0.01f, 5.f, 0.2f, "Rate", " Hz");
		configParam(FEEDBACK_PARAM, 0.f, 100.f, 15.f, "Feedback", "%");
		configParam(DEPTH_PARAM, 0.f, 100.f, 35.f, "Flange Depth", "%");
		configParam(MIX_PARAM, 0.f, 100.f, 50.f, "Mix", "%");

		configSwitch(RATE_CV_MODE_PARAM, 0.f, 2.f, 0.f, "Rate CV Mode", {"Off", "Attenuator", "Attenuverter"});
		configParam(RATE_CV_AMOUNT_PARAM, 0.f, 100.f, 100.f, "Rate CV Amount", "%");
		configSwitch(FEEDBACK_CV_MODE_PARAM, 0.f, 2.f, 0.f, "Feedback CV Mode", {"Off", "Attenuator", "Attenuverter"});
		configParam(FEEDBACK_CV_AMOUNT_PARAM, 0.f, 100.f, 100.f, "Feedback CV Amount", "%");
		configSwitch(MIX_CV_MODE_PARAM, 0.f, 2.f, 0.f, "Mix CV Mode", {"Off", "Attenuator", "Attenuverter"});
		configParam(MIX_CV_AMOUNT_PARAM, 0.f, 100.f, 100.f, "Mix CV Amount", "%");

		configInput(RATE_CV_INPUT, "Rate CV Input");
		configInput(FEEDBACK_CV_INPUT, "Feedback CV Input");
		configInput(MIX_CV_INPUT, "Mix CV Input");
		configInput(IN_L_INPUT, "Audio In L (Mono)");
		configInput(IN_R_INPUT, "Audio In R");
		configOutput(OUT_L_OUTPUT, "Audio Out L (Mono)");
		configOutput(OUT_R_OUTPUT, "Audio Out R");
		initLines();
	}

	void onSampleRateChange() override { initLines(); }
	void onReset() override { phase=0.f; fbL=fbR=0.f; initLines(); }
	void initLines() {
		int n = (int)std::ceil(APP->engine->getSampleRate() * 0.05f) + 8;
		for (auto& d : dlyL) d.init(n);
		for (auto& d : dlyR) d.init(n);
	}

	float applyCv(float base, int inputId, int modeParamId, int amountParamId, float scalePer10V, float lo, float hi) {
		int mode = (int)std::round(params[modeParamId].getValue());
		float amt = params[amountParamId].getValue() / 100.f;
		if (mode != 0 && inputs[inputId].isConnected()) {
			float v = inputs[inputId].getVoltage() / 10.f * amt;
			if (mode == 2) v = -v;
			base += v * scalePer10V;
		}
		return clampf(base, lo, hi);
	}

	void process(const ProcessArgs& args) override {
		if (dlyL[0].buf.empty()) initLines();
		float inL = inputs[IN_L_INPUT].getVoltage();
		float inR = inputs[IN_R_INPUT].isConnected() ? inputs[IN_R_INPUT].getVoltage() : inL;
		if (!inputs[IN_L_INPUT].isConnected() && !inputs[IN_R_INPUT].isConnected()) { inL = inR = 0.f; }

		int dir = (int)std::round(params[DIRECTION_PARAM].getValue());
		float rate = applyCv(params[RATE_PARAM].getValue(), RATE_CV_INPUT, RATE_CV_MODE_PARAM, RATE_CV_AMOUNT_PARAM, 5.f, 0.01f, 5.f);
		float feedback = applyCv(params[FEEDBACK_PARAM].getValue(), FEEDBACK_CV_INPUT, FEEDBACK_CV_MODE_PARAM, FEEDBACK_CV_AMOUNT_PARAM, 100.f, 0.f, 100.f) / 100.f;
		feedback = clampf(feedback, 0.f, 0.85f);
		float depth = params[DEPTH_PARAM].getValue() / 100.f;
		float mix = applyCv(params[MIX_PARAM].getValue(), MIX_CV_INPUT, MIX_CV_MODE_PARAM, MIX_CV_AMOUNT_PARAM, 100.f, 0.f, 100.f) / 100.f;

		float dirMul = (dir == 0) ? 1.f : -1.f;
		phase += args.sampleTime * rate * dirMul * 0.12f;
		phase -= std::floor(phase);

		float wetL = 0.f, wetR = 0.f, sumG = 0.f;
		float minDelay = 0.0005f;
		float maxDelay = 0.008f + depth * 0.012f; // 0.5ms to ~20ms
		for (int v = 0; v < VOICES; v++) {
			float p = std::fmod(phase + (float)v / (float)VOICES, 1.f);
			if (p < 0.f) p += 1.f;
			float g = shepardGain(p);
			float d = minDelay + p * (maxDelay - minDelay);
			float ds = d * args.sampleRate;
			float inVL = clampf(inL + fbL * feedback, -10.f, 10.f);
			float inVR = clampf(inR + fbR * feedback, -10.f, 10.f);
			dlyL[v].push(inVL);
			dlyR[v].push(inVR);
			wetL += dlyL[v].read(ds) * g;
			wetR += dlyR[v].read(ds) * g;
			sumG += g;
		}
		if (sumG > 0.001f) { wetL /= sumG; wetR /= sumG; }
		fbL = clampf(wetL, -5.f, 5.f);
		fbR = clampf(wetR, -5.f, 5.f);

		// Flanger mix: combine dry with inverted-ish wet for combs
		float outL = xfade(inL, (inL + wetL) * 0.7f, mix);
		float outR = xfade(inR, (inR + wetR) * 0.7f, mix);
		outputs[OUT_L_OUTPUT].setVoltage(clampf(outL, -10.f, 10.f));
		outputs[OUT_R_OUTPUT].setVoltage(clampf(outR, -10.f, 10.f));
	}
};

struct ShepardFlangerWidget : ModuleWidget {
	ShepardFlangerWidget(ShepardFlanger* module) {
		setModule(module);
		setPanel(createPanel(asset::plugin(pluginInstance, "res/ShepardFlanger.svg")));
		addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, 0)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, 0)));
		addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));

		float x=10.f, dx=18.f;
		addParam(createParamCentered<CKSS>(mm2px(Vec(x,40)), module, ShepardFlanger::DIRECTION_PARAM));
		addParam(createParamCentered<RoundBlackKnob>(mm2px(Vec(x+dx,40)), module, ShepardFlanger::RATE_PARAM));
		addParam(createParamCentered<RoundBlackKnob>(mm2px(Vec(x,62)), module, ShepardFlanger::FEEDBACK_PARAM));
		addParam(createParamCentered<RoundBlackKnob>(mm2px(Vec(x+dx,62)), module, ShepardFlanger::DEPTH_PARAM));
		addParam(createParamCentered<RoundBlackKnob>(mm2px(Vec(x+dx*2,62)), module, ShepardFlanger::MIX_PARAM));

		addInput(createInputCentered<PJ301MPort>(mm2px(Vec(x,88)), module, ShepardFlanger::RATE_CV_INPUT));
		addParam(createParamCentered<CKSSThree>(mm2px(Vec(x+dx,88)), module, ShepardFlanger::RATE_CV_MODE_PARAM));
		addParam(createParamCentered<Trimpot>(mm2px(Vec(x+dx*2,88)), module, ShepardFlanger::RATE_CV_AMOUNT_PARAM));
		addInput(createInputCentered<PJ301MPort>(mm2px(Vec(x,104)), module, ShepardFlanger::FEEDBACK_CV_INPUT));
		addParam(createParamCentered<CKSSThree>(mm2px(Vec(x+dx,104)), module, ShepardFlanger::FEEDBACK_CV_MODE_PARAM));
		addParam(createParamCentered<Trimpot>(mm2px(Vec(x+dx*2,104)), module, ShepardFlanger::FEEDBACK_CV_AMOUNT_PARAM));
		addInput(createInputCentered<PJ301MPort>(mm2px(Vec(x,120)), module, ShepardFlanger::MIX_CV_INPUT));
		addParam(createParamCentered<CKSSThree>(mm2px(Vec(x+dx,120)), module, ShepardFlanger::MIX_CV_MODE_PARAM));
		addParam(createParamCentered<Trimpot>(mm2px(Vec(x+dx*2,120)), module, ShepardFlanger::MIX_CV_AMOUNT_PARAM));

		addInput(createInputCentered<PJ301MPort>(mm2px(Vec(x,140)), module, ShepardFlanger::IN_L_INPUT));
		addInput(createInputCentered<PJ301MPort>(mm2px(Vec(x+dx,140)), module, ShepardFlanger::IN_R_INPUT));
		addOutput(createOutputCentered<PJ301MPort>(mm2px(Vec(x+dx*2,140)), module, ShepardFlanger::OUT_L_OUTPUT));
		addOutput(createOutputCentered<PJ301MPort>(mm2px(Vec(x+dx*3,140)), module, ShepardFlanger::OUT_R_OUTPUT));
	}
};

Model* modelShepardFlanger = createModel<ShepardFlanger, ShepardFlangerWidget>("ShepardFlanger");
