// SPDX-License-Identifier: AGPL-3.0-only
#include <juce_audio_utils/juce_audio_utils.h>
#include "Reverb.h"
using namespace juce;
using AP=AudioProcessorValueTreeState;
class Processor final : public AudioProcessor {
public:
 AP state; marina::Reverb engine;
 static AP::ParameterLayout layout(){AP::ParameterLayout x;
 auto f=[&](const char* id,const char* name,float lo,float hi,float step,float value,const char* unit){x.add(std::make_unique<AudioParameterFloat>(ParameterID{id,1},name,NormalisableRange<float>(lo,hi,step),value,AudioParameterFloatAttributes().withLabel(unit)));};
 f("mix","Mix",0,100,.1f,6,"%"); f("pre","Pre-delay",0,200,.1f,20,"ms");f("decay","Decay",.2f,12,.01f,1.2f,"s");f("size","Size",0,100,1,100,"%");f("diff","Diffusion",0,100,1,100,"%");f("width","Width",0,100,1,100,"%");f("low","Low cut",20,500,1,120,"Hz");f("high","High cut",1000,18000,10,6000,"Hz");f("mod","Mod depth",0,100,1,10,"%");f("rate","Mod rate",.05f,2,.01f,1.5f,"Hz");
 x.add(std::make_unique<AudioParameterChoice>(ParameterID{"mode",1},"Mode",StringArray{"Chamber","Room","Plate","Hall"},2));x.add(std::make_unique<AudioParameterChoice>(ParameterID{"color",1},"Color",StringArray{"1970s","1980s","Modern"},2));return x;}
 Processor():AudioProcessor(BusesProperties().withInput("Input",AudioChannelSet::stereo(),true).withOutput("Output",AudioChannelSet::stereo(),true)),state(*this,nullptr,"MARINA_STATE",layout()){}
 const String getName() const override{return "Marina Vintage Reverb";}
 bool acceptsMidi()const override{return false;} bool producesMidi()const override{return false;} bool isMidiEffect()const override{return false;}
 double getTailLengthSeconds() const override{return 15.;} int getNumPrograms()override{return 1;} int getCurrentProgram()override{return 0;} void setCurrentProgram(int)override{} const String getProgramName(int)override{return "Marina FM Professional";} void changeProgramName(int,const String&)override{}
 bool isBusesLayoutSupported(const BusesLayout& l)const override{auto a=l.getMainInputChannelSet(),b=l.getMainOutputChannelSet();return a==b&&(a==AudioChannelSet::mono()||a==AudioChannelSet::stereo());}
 float value(const char* id){return state.getRawParameterValue(id)->load();}
 marina::Params params(){marina::Params p;p.mix=value("mix");p.pre=value("pre");p.decay=value("decay");p.size=value("size");p.diffusion=value("diff");p.width=value("width");p.low=value("low");p.high=value("high");p.mod=value("mod");p.rate=value("rate");p.mode=int(value("mode"));p.color=int(value("color"));return p;}
 void prepareToPlay(double sr,int)override{engine.set(params());engine.prepare(sr);} void releaseResources()override{} void reset()override{engine.reset();}
 void processBlock(AudioBuffer<float>& b,MidiBuffer&)override{ScopedNoDenormals guard;engine.set(params());auto n=b.getNumSamples();if(b.getNumChannels()==0)return;auto* l=b.getWritePointer(0);auto* r=b.getNumChannels()>1?b.getWritePointer(1):nullptr;for(int i=0;i<n;++i){float a=l[i],z=r?r[i]:a;engine.process(a,z);l[i]=r?a:.5f*(a+z);if(r)r[i]=z;}}
 bool hasEditor()const override{return true;} AudioProcessorEditor* createEditor()override;
 void getStateInformation(MemoryBlock& out)override{if(auto xml=state.copyState().createXml())copyXmlToBinary(*xml,out);}
 void setStateInformation(const void* d,int n)override{if(auto xml=getXmlFromBinary(d,n))if(xml->hasTagName(state.state.getType()))state.replaceState(ValueTree::fromXml(*xml));}
};
class Editor final : public AudioProcessorEditor {
 Processor& proc; std::array<Slider,10> knobs;std::array<Label,10> labels;std::array<std::unique_ptr<AP::SliderAttachment>,10> attachments;ComboBox mode,color;std::unique_ptr<AP::ComboBoxAttachment> ma,ca;Label ml,cl;
public:
 Editor(Processor& p):AudioProcessorEditor(p),proc(p){setSize(720,430);const char* ids[]={"mix","pre","decay","size","diff","width","low","high","mod","rate"};const char* names[]={"MIX","PRE-DELAY","DECAY","SIZE","DIFFUSION","WIDTH","LOW CUT","HIGH CUT","MOD DEPTH","MOD RATE"};for(size_t i=0;i<knobs.size();++i){auto& s=knobs[i];s.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);s.setTextBoxStyle(Slider::TextBoxBelow,false,92,22);s.setColour(Slider::rotarySliderFillColourId,Colour(0xff52cde8));s.setColour(Slider::rotarySliderOutlineColourId,Colour(0xff354d63));s.setColour(Slider::thumbColourId,Colours::white);s.setColour(Slider::textBoxTextColourId,Colours::white);s.setColour(Slider::textBoxOutlineColourId,Colours::transparentBlack);addAndMakeVisible(s);labels[i].setText(names[i],dontSendNotification);labels[i].setJustificationType(Justification::centred);labels[i].setColour(Label::textColourId,Colour(0xffc4d7e4));addAndMakeVisible(labels[i]);attachments[i]=std::make_unique<AP::SliderAttachment>(proc.state,ids[i],s);}
 mode.addItemList(StringArray{"Chamber","Room","Plate","Hall"},1);color.addItemList(StringArray{"1970s","1980s","Modern"},1);addAndMakeVisible(mode);addAndMakeVisible(color);ma=std::make_unique<AP::ComboBoxAttachment>(proc.state,"mode",mode);ca=std::make_unique<AP::ComboBoxAttachment>(proc.state,"color",color);ml.setText("REVERB MODE",dontSendNotification);cl.setText("COLOR",dontSendNotification);addAndMakeVisible(ml);addAndMakeVisible(cl);}
 void paint(Graphics& g)override{g.fillAll(Colour(0xff101c2d));g.setColour(Colour(0xff52cde8));g.setFont(28.f);g.drawText("MARINA DSP",24,12,350,38,Justification::centredLeft);g.setColour(Colour(0xffc4d7e4));g.setFont(15.f);g.drawText("VINTAGE REVERB  /  BROADCAST SERIES",24,49,670,24,Justification::centredLeft);g.setColour(Colour(0xff25394d));g.drawHorizontalLine(78,24.f,696.f);g.setColour(Colour(0xff8fa9be));g.setFont(12.f);g.drawText("MARINA STEREO 91.7 FM   |   VST3 x64   |   0.1.0",24,400,670,20,Justification::centredLeft);}
 void resized()override{for(size_t i=0;i<knobs.size();++i){int x=24+int(i%5)*136,y=88+int(i/5)*126;labels[i].setBounds(x,y,128,20);knobs[i].setBounds(x,y+20,128,100);}ml.setBounds(24,344,116,30);mode.setBounds(144,344,192,30);cl.setBounds(365,344,60,30);color.setBounds(428,344,200,30);}
};
AudioProcessorEditor* Processor::createEditor(){return new Editor(*this);}
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Processor();}
