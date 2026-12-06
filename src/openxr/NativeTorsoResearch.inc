// XR diagnostic only. No writes, native calls, or unverified transforms used in gameplay.
// Experimental packaging checkpoint: player render-anchor investigation and visibility discovery.
struct NativeTorsoCandidate {
    kharvox::torsoResearch::Evidence evidence{};
    kharvox::torsoResearch::Axis baseline{},latest{};
    std::array<float,3> translation{},translationBase{};
    std::array<float,7> peakTranslation{};
    std::array<kharvox::torsoResearch::CameraComparison,7> cameraComparison{};
    kharvox::torsoResearch::Axis cameraBaseline{};
    bool cameraBaselineValid{};
    unsigned stage{99};std::uint64_t identity{};
    std::string type;unsigned link{},offset{},stride{};
};
struct NativeBodyRenderLead {
    std::uintptr_t identity{};std::string type;
    std::array<float,3> origin{},originBase{},playerBase{};
    kharvox::torsoResearch::Axis axis{},axisBase{};
    std::array<float,7> peakRotation{},peakOrigin{},peakPlayer{},sumError{};
    std::array<unsigned,7> samples{};
    unsigned stage{99};
};
struct NativeTorsoResearch {
    std::unordered_map<std::uint64_t,NativeTorsoCandidate> candidates;
    std::unordered_map<unsigned,NativeBodyRenderLead> renderLeads;
    float playerMotion{};std::array<float,3> playerBase{};bool playerBaseValid{};
    unsigned stage{99},samples{},cinematicSamples{},followup{},selectedMask{};
    std::array<unsigned,12> childLinks{};unsigned childCount{},linkCursor{};
    struct JointLead{unsigned parentLink{},field{};};
    std::array<JointLead,8> jointLeads{};unsigned jointCount{},jointCursor{};
    std::uint64_t last{},generation{},owner{};
    float yaw{},pitch{},height{},peakYaw{},peakPitch{},peakHeight{},stickPeak{},movePeak{};
    bool baseline{},armed{};
    float hipYaw{},hipBaseYaw{},hipPeak{};unsigned hipSamples{};bool hipValid{},hipBaseline{},captureReady{};
    kharvox::torsoResearch::Axis cameraAxis{};bool cameraAxisValid{};
};
NativeTorsoResearch nativeTorso{};
bool nativeTorsoFocused(){return s.vrHandMenu.allInvestigations;}
bool nativeTorsoAdaptive(){
    const auto& m=s.vrHandMenu;
    return m.manualResearchGroup==18&&!m.anchorComparisonActive&&!m.anchorFreePlay;
}
bool nativeTorsoPlayer(std::uintptr_t base,std::uintptr_t& owner){
    // Same managed local-player list signature as the native sequence observer.
    static const bool verified=nativeKillSignatureVerified()&&guidedNativeSignature(base,0x35a69d,
        std::array<unsigned char,7>{0x48,0x8b,0x05,0x2c,0x50,0x7b,0x05});
    std::uint64_t field{};std::uintptr_t game{},vt{},list{},again{},gameAgain{};
    int count{};struct Entry {std::uint32_t id,check;std::uintptr_t entity;};Entry a{},b{};
    if(!verified||!guidedReadNative(base+0x3035f10,field)||field!=0x20000a5d48ull
        ||!guidedReadNative(base+0x5b0f6d0,game)||!guidedReadNative(game,vt)||vt!=base+0x201e3d8
        ||!guidedReadNative(game+0xa5d50,list)||!guidedReadNative(game+0xa5d58,count)||count<1||count>4
        ||!guidedReadNative(list,a)||!a.entity||a.id!=a.check||a.id==0x1fffffe
        ||!guidedReadNative(base+0x5b0f6d0,gameAgain)||gameAgain!=game
        ||!guidedReadNative(game+0xa5d50,again)||again!=list||!guidedReadNative(list,b)
        ||a.id!=b.id||a.check!=b.check||a.entity!=b.entity)return false;
    std::uintptr_t physicsTable{};
    if(!guidedReadNative(a.entity+0x14e58,physicsTable)||physicsTable!=base+0x28589b0)return false;
    owner=a.entity;return true;
}
std::string nativeTorsoType(std::uintptr_t base,std::uintptr_t ptr){
    std::uintptr_t vt{},col{};std::array<std::uint32_t,6> locator{};
    if(!guidedReadNative(ptr,vt)||vt<base+8||vt-base>=0x4000000
        ||!guidedReadNative(vt-8,col)||col<base||col-base>=0x4000000
        ||!guidedReadNative(col,locator)||locator[0]!=1||locator[5]!=col-base
        ||locator[3]>=0x4000000)return {};
    std::array<char,96> name{};if(!guidedReadNative(base+locator[3]+16,name))return {};
    name.back()=0;std::string label(name.data());
    if(label.find("Animator")==std::string::npos&&label.find("RenderModel")==std::string::npos
        &&label.find("Skeleton")==std::string::npos&&label.find("Animation")==std::string::npos
        &&label.find("Animated")==std::string::npos&&label.find("Torso")==std::string::npos
        &&label.find("Physics")==std::string::npos&&label.find("RenderEntity")==std::string::npos
        &&label.find("RenderObject")==std::string::npos&&label.find("ModelInstance")==std::string::npos
        &&label.find("PlayerBody")==std::string::npos)return {};
    return label;
}
void nativeTorsoBegin(unsigned stage){
    if(stage==0)nativeTorso={};
    auto& n=nativeTorso;n.stage=stage;n.samples=0;n.cinematicSamples=0;n.last=0;n.baseline=false;
    n.peakYaw=n.peakPitch=n.peakHeight=n.stickPeak=n.movePeak=0;
    n.hipPeak=0;n.hipSamples=0;n.hipBaseline=false;n.hipValid=false;n.captureReady=false;
    n.playerMotion=0;n.playerBaseValid=false;
    for(auto& kv:n.renderLeads){auto& c=kv.second;c.stage=99;if(stage<7){c.samples[stage]=0;c.peakRotation[stage]=c.peakOrigin[stage]=c.peakPlayer[stage]=c.sumError[stage]=0;}}
    for(auto& kv:n.candidates){kv.second.stage=99;if(stage<7){kv.second.evidence.count[stage]=0;kv.second.evidence.peak[stage]=0;kv.second.peakTranslation[stage]=0;kv.second.cameraComparison[stage]={};kv.second.cameraBaselineValid=false;}}
}
template<std::size_t N> void nativeTorsoScan(const std::array<unsigned char,N>& bytes,unsigned link,std::uintptr_t identity,const std::string& type,unsigned extent=N,bool jointArray=false){
    auto& n=nativeTorso;const auto stage=n.stage;if(stage>=7)return;
    extent=std::min<unsigned>(extent,static_cast<unsigned>(N));
    for(unsigned stride:{3u,4u})for(unsigned off=0;off+(stride*2+3)*4<=extent;off+=jointArray?48:4){
        if(jointArray&&stride!=4)break;
        if(nativeTorsoFocused()&&link==0xffffffffu&&!kharvox::torsoResearch::retainedInline(off,stride))continue;
        kharvox::torsoResearch::Axis a{};
        for(unsigned row=0;row<3;++row)std::memcpy(a.data()+row*3,bytes.data()+off+row*stride*4,12);
        if(!kharvox::torsoResearch::rotation(a))continue;
        const std::uint64_t key=(std::uint64_t(link)<<32)|(std::uint64_t(off)<<1)|(stride==4);
        auto it=n.candidates.find(key);
        if(it==n.candidates.end()){
            if(n.candidates.size()>=4096)continue;
            NativeTorsoCandidate c{};c.type=type;c.link=link;c.offset=off;c.stride=stride;c.evidence.typed=link!=0xffffffffu;
            it=n.candidates.emplace(key,std::move(c)).first;
        }
        auto& c=it->second;
        if(c.identity!=identity){c.evidence={};c.peakTranslation={};c.cameraComparison={};c.cameraBaselineValid=false;c.evidence.typed=link!=0xffffffffu;c.identity=identity;c.stage=99;}
        std::array<float,3> pos{};bool posOk=stride==4&&off+48<=extent;
        if(posOk)for(unsigned j=0;j<3;++j){std::memcpy(&pos[j],bytes.data()+off+(j*4+3)*4,4);posOk=posOk&&std::isfinite(pos[j])&&std::abs(pos[j])<1000000.f;}
        if(c.stage!=stage){c.stage=stage;c.baseline=a;c.translationBase=pos;c.evidence.count[stage]=0;c.evidence.peak[stage]=0;c.peakTranslation[stage]=0;c.cameraComparison[stage]={};c.cameraBaselineValid=false;}
        if(posOk){c.translation=pos;float d2=0;for(unsigned j=0;j<3;++j){const float d=pos[j]-c.translationBase[j];d2+=d*d;}c.peakTranslation[stage]=std::max(c.peakTranslation[stage],std::sqrt(d2));}
        c.latest=a;++c.evidence.count[stage];
        const float motion=kharvox::torsoResearch::change(c.baseline,a);
        c.evidence.peak[stage]=std::max(c.evidence.peak[stage],motion);
        if(n.cameraAxisValid){
            if(!c.cameraBaselineValid&&c.evidence.count[stage]==1){
                c.cameraBaseline=n.cameraAxis;c.cameraBaselineValid=true;
            }
            if(c.cameraBaselineValid)c.cameraComparison[stage].add(motion,
                kharvox::torsoResearch::change(c.cameraBaseline,n.cameraAxis));
        }
    }
}
// Prop render origin +0x78 and axis +0x84 are hypotheses for this separate typed player link.
void nativeTorsoRenderSample(std::uintptr_t base,std::uintptr_t owner,unsigned link,std::uintptr_t ptr,
    const std::string& type,const std::array<float,3>& physics,bool physicsValid){
    auto& n=nativeTorso;const unsigned stage=n.stage;
    if(stage>=7||!ptr||!physicsValid||(n.renderLeads.size()>=32&&n.renderLeads.find(link)==n.renderLeads.end()))return;
    if(type.find("Render")==std::string::npos&&type.find("ModelInstance")==std::string::npos&&type.find("PlayerBody")==std::string::npos)return;
    std::array<float,18> data{};std::uintptr_t again{};
    if(!guidedReadNative(ptr+0x78,data)||!guidedReadNative(owner+link,again)||again!=ptr||nativeTorsoType(base,ptr)!=type)return;
    std::array<float,3> pos{};std::copy_n(data.begin(),3,pos.begin());
    kharvox::torsoResearch::Axis axis{};std::copy_n(data.begin()+3,9,axis.begin());
    if(!kharvox::torsoResearch::rotation(axis))return;
    for(float v:pos)if(!std::isfinite(v)||std::abs(v)>1000000.f)return;
    auto& c=n.renderLeads[link];
    if(c.identity!=ptr){c={};c.identity=ptr;c.type=type;log("[GUIDED-TEST] [BODY-RENDER] link="+std::to_string(link)+" type="+type+" layout=PROP_HYPOTHESIS");}
    if(c.stage!=stage){c.stage=stage;c.originBase=pos;c.axisBase=axis;c.playerBase=physics;c.samples[stage]=0;c.peakRotation[stage]=c.peakOrigin[stage]=c.peakPlayer[stage]=c.sumError[stage]=0;}
    c.origin=pos;c.axis=axis;++c.samples[stage];
    c.peakRotation[stage]=std::max(c.peakRotation[stage],kharvox::torsoResearch::change(c.axisBase,axis));
    c.peakOrigin[stage]=std::max(c.peakOrigin[stage],kharvox::torsoResearch::distance(pos,c.originBase));
    c.peakPlayer[stage]=std::max(c.peakPlayer[stage],kharvox::torsoResearch::distance(physics,c.playerBase));
    std::array<float,3> renderDelta{},playerDelta{};
    for(unsigned j=0;j<3;++j){renderDelta[j]=pos[j]-c.originBase[j];playerDelta[j]=physics[j]-c.playerBase[j];}
    c.sumError[stage]+=kharvox::torsoResearch::distance(renderDelta,playerDelta);
}
void nativeTorsoRank(bool choose){
    auto& n=nativeTorso;
    std::vector<const NativeTorsoCandidate*> ranked;
    const auto follow=static_cast<kharvox::torsoResearch::Followup>(n.followup);
    for(const auto& kv:n.candidates)if(kharvox::torsoResearch::score(kv.second.evidence,follow)>=0)ranked.push_back(&kv.second);
    std::sort(ranked.begin(),ranked.end(),[follow](const auto* a,const auto* b){
        const float sa=kharvox::torsoResearch::score(a->evidence,follow),sb=kharvox::torsoResearch::score(b->evidence,follow);
        if(sa!=sb)return sa>sb;if(a->link!=b->link)return a->link<b->link;
        if(a->offset!=b->offset)return a->offset<b->offset;return a->stride<b->stride;
    });
    log("[GUIDED-TEST] [NATIVE-TORSO] stage="+std::to_string(n.stage)+" candidates="+std::to_string(n.candidates.size())
        +" ranked="+std::to_string(ranked.size())+" samples="+std::to_string(n.samples)+" recorded_mask="+std::to_string(n.selectedMask)+" hypothesis_only=1");
    for(unsigned i=0;i<std::min<std::size_t>(ranked.size(),24);++i){
        const auto& c=*ranked[i];std::ostringstream l;l<<"[GUIDED-TEST] [NATIVE-TORSO] rank="<<i+1<<" type="<<c.type
            <<" root_link="<<c.link<<" offset="<<c.offset<<" stride="<<c.stride<<" score="<<kharvox::torsoResearch::score(c.evidence,follow)<<" peak_deg=";
        for(float v:c.evidence.peak)l<<v<<',';l<<" samples=";for(auto v:c.evidence.count)l<<v<<',';
        l<<" matrix=";for(float v:c.latest)l<<v<<',';l<<" translation=";for(float v:c.translation)l<<v<<',';
        l<<" translation_peak=";for(float v:c.peakTranslation)l<<v<<',';log(l.str());
    }
    // Log the four retained leads even if their ranking drops to zero.
    for(unsigned off:kharvox::torsoResearch::retainedInlineOffsets){
        const auto key=(std::uint64_t(0xffffffffu)<<32)|(std::uint64_t(off)<<1);
        const auto it=n.candidates.find(key);
        if(it==n.candidates.end()){log("[GUIDED-TEST] [NATIVE-TORSO] retained_lead="+std::to_string(off)+" unavailable=1");continue;}
        if(n.stage>=7)continue;
        const auto& c=it->second;const auto& cmp=c.cameraComparison[n.stage];
        log("[GUIDED-TEST] [NATIVE-TORSO] retained_lead="+std::to_string(off)
            +" stage="+std::to_string(n.stage)+" candidate_peak="+std::to_string(c.evidence.peak[n.stage])
            +" paired_samples="+std::to_string(cmp.samples)+" camera_peak="+std::to_string(cmp.peakCamera)
            +" camera_mean_motion_error="+std::to_string(cmp.meanError())+" hypothesis_only=1");
    }
    // Preserve useful partial evidence even if a lead has not met every
    // ranking requirement yet. Log only the largest changes of this stage.
    if(n.stage<7){
        std::vector<const NativeTorsoCandidate*> moving;
        for(const auto& kv:n.candidates)if(kv.second.evidence.count[n.stage]>=3&&kv.second.evidence.peak[n.stage]>=3.f)moving.push_back(&kv.second);
        std::sort(moving.begin(),moving.end(),[&](const auto* a,const auto* b){return a->evidence.peak[n.stage]>b->evidence.peak[n.stage];});
        for(unsigned i=0;i<std::min<std::size_t>(moving.size(),16);++i){const auto& c=*moving[i];log("[GUIDED-TEST] [NATIVE-TORSO] PARTIAL_MOTION stage="+std::to_string(n.stage)+" type="+c.type+" link="+std::to_string(c.link)+" offset="+std::to_string(c.offset)+" peak_deg="+std::to_string(c.evidence.peak[n.stage]));}
    }
    if(nativeTorsoFocused()&&n.stage<7){
        for(const auto& kv:n.renderLeads){const auto& c=kv.second;const auto i=n.stage;const float err=c.samples[i]?c.sumError[i]/float(c.samples[i]):0.f;
            log("[GUIDED-TEST] [BODY-RENDER] stage="+std::to_string(i)+" link="+std::to_string(kv.first)+" type="+c.type
                +" paired="+std::to_string(c.samples[i])+" rotation="+std::to_string(c.peakRotation[i])+" render_motion="+std::to_string(c.peakOrigin[i])
                +" player_motion="+std::to_string(c.peakPlayer[i])+" mean_delta_error="+std::to_string(err)+" NOT_VALIDATED");
            if(i==5&&kharvox::torsoResearch::bodyLead(c.peakRotation,c.samples)&&kharvox::torsoResearch::renderMotionLead(c.peakPlayer[i],c.peakOrigin[i],err,c.samples[i]))
                log("[GUIDED-TEST] [BODY-RENDER] ANCHOR_LEAD link="+std::to_string(kv.first)+" type="+c.type+" NOT_VALIDATED");
        }
        log("[GUIDED-TEST] [BODY-RENDER] candidates="+std::to_string(n.renderLeads.size())+" player_motion="+std::to_string(n.playerMotion)+" no_render_writes=1");
    }
    if(nativeTorsoFocused()&&n.stage+1==kharvox::torsoResearch::focusedSteps){
        unsigned leads=0;
        for(const auto& kv:n.candidates){const auto& c=kv.second;
            if(!kharvox::torsoResearch::bodyLead(c.evidence.peak,c.evidence.count))continue;
            ++leads;log("[GUIDED-TEST] [NATIVE-TORSO] BODY_REFERENCE_LEAD type="+c.type
                +" link="+std::to_string(c.link)+" offset="+std::to_string(c.offset)+" stride="+std::to_string(c.stride)
                +" head_only="+std::to_string(c.evidence.peak[1])+" body_only="+std::to_string(c.evidence.peak[4])+" NOT_VALIDATED");
        }
        log("[GUIDED-TEST] [NATIVE-TORSO] body_reference_leads="+std::to_string(leads)+" recorded_mask="+std::to_string(n.selectedMask)+" no_joint_validated=1");
    }
    if(choose){
        n.followup=ranked.empty()?kharvox::torsoResearch::RepeatBody:kharvox::torsoResearch::followup(ranked.front()->evidence);
        log("[GUIDED-TEST] [NATIVE-TORSO] adaptive_followup="+std::to_string(n.followup)+" no_joint_validated=1");
    }
}
void serviceNativeTorsoProbe(std::uint64_t now){
    auto& n=nativeTorso;
    if(!nativeTorsoAdaptive()||s.vrHandMenu.mode!=kharvox::VrHandMenuMode::Closed||n.stage>=7){n.armed=false;return;}
    if(nativeTorsoFocused()&&n.captureReady)return; // freeze evidence before pointing at RECORD
    if(n.last&&now-n.last<200)return;n.last=now;
    const auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    std::uintptr_t owner{};if(!nativeTorsoPlayer(base,owner))return;
    const auto gen=KharvoxCameraLevelTransitionGeneration();
    if(n.generation!=gen||n.owner!=owner){n.candidates.clear();n.renderLeads.clear();n.playerBaseValid=false;n.playerMotion=0;n.samples=0;n.baseline=false;n.generation=gen;n.owner=owner;n.selectedMask=0;n.childLinks={};n.childCount=n.linkCursor=n.jointCount=n.jointCursor=0;n.cinematicSamples=0;n.peakYaw=n.peakPitch=n.peakHeight=n.stickPeak=n.movePeak=0;n.hipPeak=0;n.hipSamples=0;n.hipBaseline=false;n.hipValid=false;n.captureReady=false;}
    if(nativeTorsoFocused()){
        const auto& l=s.leftGripController;const auto& r=s.rightGripController;
        n.hipValid=s.head.valid&&s.trackingHeadPositionValid&&l.valid&&r.valid&&l.positionTracked&&r.positionTracked
            &&kharvox::torsoResearch::hipReference(r.position.x-l.position.x,r.position.y-l.position.y,
                r.position.z-l.position.z,s.trackingHeadPosition.y-l.position.y,s.trackingHeadPosition.y-r.position.y,n.hipYaw);
        if(!n.hipValid)return;
        if(!n.hipBaseline){n.hipBaseYaw=n.hipYaw;n.hipBaseline=true;}
        n.hipPeak=std::max(n.hipPeak,std::abs(std::remainder(n.hipYaw-n.hipBaseYaw,360.f)));++n.hipSamples;
    }
    if(!n.armed){n.armed=true;
        if(nativeTorsoFocused())KharvoxCameraProbeBodyRenderSettings();
        for(const auto rva:{0x2253020u,0x2294ce0u,0x22a2a98u,0x22a2af0u,0x2585e10u,0x25ffcf8u,0x22a76b8u,0x22a76c8u}){
            std::array<char,48> label{};if(guidedReadNative(base+rva,label)){label.back()=0;log("[GUIDED-TEST] [NATIVE-TORSO] static_name_rva="+std::to_string(rva)+" value="+label.data());}
        }
        for(const auto rva:{0xc40596u,0xde57c5u}){
            std::array<unsigned char,128> code{};if(guidedReadNative(base+rva-32,code)){
                std::ostringstream l;l<<"[GUIDED-TEST] [NATIVE-TORSO] code_rva="<<std::hex<<rva-32<<" bytes=";
                for(auto b:code)l<<std::setw(2)<<std::setfill('0')<<unsigned(b);log(l.str());
            }
        }
    }
    // Bounded read of the known player allocation, then a maximum of twelve
    // RTTI-confirmed direct child objects. Never chase arbitrary pointers.
    std::array<unsigned char,0x15000> root{};
    if(!guidedReadNative(owner,root))return;
    std::uintptr_t again{};if(!nativeTorsoPlayer(base,again)||again!=owner)return;
    float cameraOrigin[3]{};
    n.cameraAxisValid=KharvoxCameraGetBodyPose(cameraOrigin,n.cameraAxis.data())&&kharvox::torsoResearch::rotation(n.cameraAxis);
    std::array<float,3> playerOrigin{};const bool playerValid=KharvoxCameraGetPlayerPhysicsOrigin(playerOrigin.data());
    if(playerValid){if(!n.playerBaseValid){n.playerBase=playerOrigin;n.playerBaseValid=true;}n.playerMotion=std::max(n.playerMotion,kharvox::torsoResearch::distance(playerOrigin,n.playerBase));}
    if(nativeTorsoFocused()){
        std::uintptr_t render{};std::memcpy(&render,root.data()+0x408,8);
        const auto type=nativeTorsoType(base,render);
        if(n.samples==0)log("[GUIDED-TEST] [BODY-RENDER] direct_link=1032 type="+(type.empty()?std::string("unresolved"):type));
        if(!type.empty())nativeTorsoRenderSample(base,owner,0x408,render,type,playerOrigin,playerValid);
    }
    // Amortize pointer discovery: at most 512 candidate pointer probes per
    // 200ms sample. Revalidate links before using them; bounded depth one.
    for(unsigned work=0;work<(nativeTorsoFocused()?512u:128u)&&n.childCount<n.childLinks.size();++work){
        const unsigned off=8+(n.linkCursor++%((root.size()-8)/8))*8;
        std::uintptr_t p{};std::memcpy(&p,root.data()+off,8);
        if(p<0x10000||p==owner||p%8||(p>=base&&p-base<0x8000000)
            ||std::find(n.childLinks.begin(),n.childLinks.begin()+n.childCount,off)!=n.childLinks.begin()+n.childCount)continue;
        const auto candidateType=nativeTorsoType(base,p);
        if(candidateType.empty())continue;
        if(nativeTorsoFocused()&&candidateType.find("Render")==std::string::npos
            &&candidateType.find("ModelInstance")==std::string::npos&&candidateType.find("PlayerBody")==std::string::npos)continue;
        n.childLinks[n.childCount++]=off;
    }
    unsigned children=0;std::array<std::uintptr_t,12> visited{};
    for(unsigned i=0;i<n.childCount;++i){
        const unsigned off=n.childLinks[i];std::uintptr_t p{};std::memcpy(&p,root.data()+off,8);
        if(!p||p==owner||std::find(visited.begin(),visited.begin()+children,p)!=visited.begin()+children)continue;
        auto type=nativeTorsoType(base,p);if(type.empty())continue;
        std::array<unsigned char,0x1000> data{};if(!guidedReadNative(p,data))continue;
        std::uintptr_t current{};if(!guidedReadNative(owner+off,current)||current!=p||nativeTorsoType(base,p)!=type)continue;
        visited[children++]=p;
        if(nativeTorsoFocused()){
            if(off!=0x408)nativeTorsoRenderSample(base,owner,off,p,type,playerOrigin,playerValid);
        }else nativeTorsoScan(data,off,p,type);
        if(!nativeTorsoFocused()&&(type.find("Animator")!=std::string::npos||type.find("Skeleton")!=std::string::npos||type.find("Animated")!=std::string::npos||type.find("Animation")!=std::string::npos)){
            // Follow array-shaped fields only from recognised animation objects.
            // Count and a run of plausible 3x4 rotations must both validate.
            const auto readJoint=[&](unsigned field,bool discover){
                std::uintptr_t ptr{},verifyPtr{};unsigned count{},verifyCount{};
                std::memcpy(&ptr,data.data()+field,8);std::memcpy(&count,data.data()+field+8,4);
                if(ptr<0x10000||ptr==p||ptr%4||count<4||count>128)return false;
                std::array<unsigned char,128*48> joints{};SIZE_T got{};const unsigned size=count*48;
                if(!ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<const void*>(ptr),joints.data(),size,&got)||got!=size
                    ||!guidedReadNative(p+field,verifyPtr)||verifyPtr!=ptr||!guidedReadNative(p+field+8,verifyCount)||verifyCount!=count)return false;
                unsigned plausible=0;for(unsigned j=0;j<std::min(count,8u);++j){kharvox::torsoResearch::Axis a{};for(unsigned r=0;r<3;++r)std::memcpy(a.data()+r*3,joints.data()+j*48+r*16,12);if(kharvox::torsoResearch::rotation(a))++plausible;}
                if(plausible<4)return false;
                const unsigned key=0x80000000u|((off/8)<<12)|(field/8);
                if(discover)log("[GUIDED-TEST] [NATIVE-TORSO] JOINT_ARRAY_CANDIDATE parent_link="+std::to_string(off)+" field="+std::to_string(field)+" count="+std::to_string(count)+" plausible_prefix="+std::to_string(plausible)+" NOT_DECODED");
                nativeTorsoScan(joints,key,ptr,type+"/matrix_array",size,true);return true;
            };
            for(unsigned j=0;j<n.jointCount;++j)if(n.jointLeads[j].parentLink==off)readJoint(n.jointLeads[j].field,false);
            for(unsigned work=0;work<8&&n.jointCount<n.jointLeads.size();++work){
                const unsigned field=8+(n.jointCursor++%((data.size()-20)/8))*8;
                bool seen=false;for(unsigned j=0;j<n.jointCount;++j)if(n.jointLeads[j].parentLink==off&&n.jointLeads[j].field==field)seen=true;
                if(!seen&&readJoint(field,true))n.jointLeads[n.jointCount++]={off,field};
            }
        }
    }
    nativeTorsoScan(root,0xffffffffu,owner,"managed_player_inline");
    if(!s.head.valid||!s.trackingHeadPositionValid)return;
    const auto raw=rotateVector(s.views[0].pose.orientation,{0.f,0.f,-1.f});
    const float rawYaw=std::atan2(-raw.x,-raw.z)*57.2957795f,rawPitch=std::asin(std::clamp(raw.y,-1.f,1.f))*57.2957795f;
    if(!n.baseline){n.baseline=true;n.yaw=rawYaw;n.pitch=rawPitch;n.height=s.trackingHeadPosition.y;}
    n.peakYaw=std::max(n.peakYaw,std::abs(std::remainder(rawYaw-n.yaw,360.f)));
    n.peakPitch=std::max(n.peakPitch,std::abs(rawPitch-n.pitch));
    n.peakHeight=std::max(n.peakHeight,std::abs(s.trackingHeadPosition.y-n.height));
    n.stickPeak=std::max(n.stickPeak,std::abs(s.rightStick.x));
    n.movePeak=std::max(n.movePeak,std::max(std::abs(s.leftStick.x),std::abs(s.leftStick.y)));
    ++n.samples;if(KharvoxCameraCutsceneActive())++n.cinematicSamples;
    if(nativeTorsoFocused()&&n.samples>=10&&n.hipSamples>=10
        &&kharvox::torsoResearch::referenceAction(n.stage,n.peakYaw,n.hipPeak,n.stickPeak,n.movePeak)
        &&(n.stage!=5||n.playerMotion>=12.f)
        &&(n.stage!=0||n.linkCursor>=((root.size()-8)/8)+10*512u||n.childCount==n.childLinks.size())
        &&std::abs(std::remainder(rawYaw-n.yaw,360.f))<=12.f
        &&std::abs(std::remainder(n.hipYaw-n.hipBaseYaw,360.f))<=12.f
        &&std::abs(s.rightStick.x)<=.2f&&std::abs(s.leftStick.x)<=.2f&&std::abs(s.leftStick.y)<=.2f){
        n.captureReady=true;
        log("[GUIDED-TEST] [NATIVE-TORSO] reference capture frozen before RECORD");
    }
    float origin[3]{},axis[9]{},physics[3]{};
    const bool pose=KharvoxCameraGetBodyPose(origin,axis),player=KharvoxCameraGetPlayerPhysicsOrigin(physics);
    std::ostringstream l;l<<"[GUIDED-TEST] [NATIVE-TORSO] sample="<<n.samples<<" stage="<<n.stage<<" generation="<<gen
        <<" children="<<children<<" joint_arrays="<<n.jointCount<<" gameplay="<<KharvoxCameraGameplayActive()<<" cinematic="<<KharvoxCameraCutsceneActive()
        <<" raw_yaw="<<rawYaw<<" raw_pitch="<<rawPitch<<" residual_yaw="<<s.head.yaw<<" residual_pitch="<<s.head.pitch<<" height="<<s.trackingHeadPosition.y
        <<" hip_reference_valid="<<n.hipValid<<" hip_yaw="<<n.hipYaw<<" hip_peak="<<n.hipPeak<<" hip_samples="<<n.hipSamples
        <<" turn="<<s.rightStick.x<<" move="<<s.leftStick.x<<','<<s.leftStick.y<<" camera_valid="<<pose<<" physics_valid="<<player;
    if(pose){l<<" camera=";for(float v:origin)l<<v<<',';l<<" axis=";for(float v:axis)l<<v<<',';}
    if(player){l<<" physics=";for(float v:physics)l<<v<<',';}
    log(l.str());
}
