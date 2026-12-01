template<class T> bool guidedReadNative(std::uintptr_t address,T& value){
    SIZE_T bytes=0;
    return address>=0x10000u&&ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<const void*>(address),&value,sizeof(value),&bytes)&&bytes==sizeof(value);
}
template<std::size_t N> bool guidedNativeSignature(std::uintptr_t base,std::uintptr_t rva,const std::array<unsigned char,N>& expected){
    std::array<unsigned char,N> actual{};
    return base&&guidedReadNative(base+rva,actual)&&actual==expected;
}
bool nativeKillSignatureVerified(){
    const auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    static const bool verified=
        guidedNativeSignature(base,0xbbba13,std::array<unsigned char,26>{0x48,0x8b,0x05,0xb6,0x3c,0xf5,0x04,0x48,0x8b,0x91,0xb0,0x01,0x00,0x00,0x48,0x8b,0x88,0x30,0xfe,0x49,0x00,0xe8,0x03,0x3b,0x0e,0x00})&&
        guidedNativeSignature(base,0xc9f580,std::array<unsigned char,28>{0x40,0x53,0x48,0x83,0xec,0x20,0x48,0x63,0xc2,0x48,0x69,0xd0,0xa8,0xad,0x00,0x00,0x49,0x63,0xd8,0x48,0xc1,0xe3,0x05,0x48,0x03,0x5c,0x0a,0x60})&&
        guidedNativeSignature(base,0xb06f02,std::array<unsigned char,8>{0x49,0x8b,0x45,0x30,0x8b,0x5c,0x06,0x0c})&&
        guidedNativeSignature(base,0xb06f64,std::array<unsigned char,18>{0xff,0xc7,0x48,0x8d,0x76,0x20,0x81,0xff,0xec,0x01,0x00,0x00,0x0f,0x8e,0x4b,0xff,0xff,0xff})&&
        guidedNativeSignature(base,0xb06f76,std::array<unsigned char,22>{0x49,0x8b,0x45,0x30,0x8b,0x90,0xcc,0x0a,0x00,0x00,0x03,0x90,0x6c,0x02,0x00,0x00,0x03,0x90,0xec,0x0a,0x00,0x00})&&
        guidedNativeSignature(base,0xb07001,std::array<unsigned char,7>{0x48,0x8d,0x15,0x38,0x4c,0x70,0x01});
    return verified;
}

// Read only the observed slot 0, not a sum of potentially duplicate slots.
bool readNativeKillTotal(std::uintptr_t& identity,std::uint64_t& total){
    if(!nativeKillSignatureVerified())return false;
    const auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    std::uintptr_t game{},metrics{},data{},again{},metricsAgain{};
    std::array<std::int32_t,80> buckets{};
    if(!guidedReadNative(base+0x5b0f6d0,game)||!game
        ||!guidedReadNative(game+0x49fe30,metrics)||!metrics
        ||!guidedReadNative(metrics+0x60,data)||!data
        ||!guidedReadNative(data+0x3c6c,buckets)
        ||!guidedReadNative(metrics+0x60,again)||again!=data
        ||!guidedReadNative(game+0x49fe30,metricsAgain)||metricsAgain!=metrics)return false;
    total=0;
    for(unsigned i=0;i<10;++i){const auto v=buckets[i*8];if(v<0||v>100000000)return false;total+=v;}
    identity=data;return true;
}
bool saveKillStats(){
    auto& k=s.killStats;
    const auto path=kharvox::runtimePathA("observed_kills.cfg"),tmp=path+".tmp";
    {std::ofstream out(tmp,std::ios::trunc);out<<"schema 1\n"<<k.campaign<<' '<<k.lifetime<<'\n';out.flush();if(!out)return false;}
    if(!MoveFileExA(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return false;
    k.dirty=false;k.lastSave=GetTickCount64();return true;
}
int readCurrentNativeMission(std::string* rawIdentity);
void serviceKillStats(bool playable,bool frontMenu,std::uint64_t generation,std::uint64_t now){
    auto& k=s.killStats;
    if(!k.loaded){
        k.loaded=true;
        std::ifstream in(kharvox::runtimePathA("observed_kills.cfg"));
        std::string tag;unsigned schema{};std::uint64_t campaign{},lifetime{};
        if(in>>tag>>schema>>campaign>>lifetime&&tag=="schema"&&schema==1&&campaign<=lifetime&&lifetime<1000000000000ULL){k.campaign=campaign;k.lifetime=lifetime;}
    }
    const bool wasBlocked=k.awaitingRollback;
    kharvox::observeKillDeaths(k,KharvoxHudCampaignSessionDeaths());
    if(frontMenu){kharvox::invalidateKillStats(k);}
    else if(playable&&(!k.lastPoll||now-k.lastPoll>=50)){
        k.lastPoll=now;
        std::uintptr_t identity{};std::uint64_t total{};
        if(readNativeKillTotal(identity,total)){
            const auto prior=k.session;
            const int mission=readCurrentNativeMission(nullptr);
            kharvox::observeKillStats(k,identity,generation,mission,total,now);
            if(k.session!=prior)log("[KILL-STATS] candidate slot=0 total="+std::to_string(k.current)+" delta="+std::to_string(k.session-prior)+" session="+std::to_string(k.session)+" mission="+std::to_string(mission));
        }else{
            if(k.valid||!k.hasObservation){static std::uint64_t lastFailure{};
                if(!lastFailure||now-lastFailure>=5000){lastFailure=now;log("[KILL-STATS] native sample unavailable; signature="+std::to_string(nativeKillSignatureVerified()));}}
            kharvox::invalidateKillStats(k);
        }
    }
    if(wasBlocked!=k.awaitingRollback)log(std::string("[KILL-STATS] ")+(k.awaitingRollback?"credit blocked: awaiting native rollback":"rollback/new mission confirmed; high-water guard active")+" mission="+std::to_string(k.mission)+" native="+std::to_string(k.current)+" high_water="+std::to_string(k.highWater));
    if(k.dirty&&(!playable||now-k.lastSave>=1000)&&!saveKillStats())k.lastSave=now;
}

// Signature-gated native map identity. Unknown layouts remain unresolved.
std::string readCandidateMapString(std::uintptr_t address){
    std::uint32_t length{};std::uintptr_t ptr{};
    if(!guidedReadNative(address+8,length)||length==0||length>255||!guidedReadNative(address+16,ptr)||ptr<0x10000)return {};
    std::array<char,256> bytes{};SIZE_T count{};
    if(!ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<const void*>(ptr),bytes.data(),length,&count)||count!=length)return {};
    std::string value(bytes.data(),length);
    if(!value.empty()&&value.back()=='\0')value.pop_back();
    for(unsigned char ch:value)if(ch<32||ch>126)return {};
    return value;
}
int readCurrentNativeMission(std::string* rawIdentity=nullptr){
    if(!nativeKillSignatureVerified()){if(rawIdentity)*rawIdentity="kill-signature-mismatch";return -1;}
    const auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));std::uintptr_t game{},again{};
    if(!guidedReadNative(base+0x5b0f6d0,game)||!game){if(rawIdentity)*rawIdentity="game-pointer-unavailable";return -1;}
    const auto map=readCandidateMapString(game+0x285c18);
    const auto file=readCandidateMapString(game+0x29a080);
    if(!guidedReadNative(base+0x5b0f6d0,again)||again!=game)return -1;
    if(rawIdentity)*rawIdentity="name=["+map+"] file=["+file+"]";
    return kharvox::levelMissionFromNativeFields(map,file);
}
void serviceMapIdentityResearch(bool playable,std::uint64_t now){
    static std::uint64_t last{};static std::string old;
    if(!playable||now-last<500)return;last=now;
    std::string raw;
    const int mission=readCurrentNativeMission(&raw);
    const auto value=raw+" mission="+std::to_string(mission)+" generation="+std::to_string(KharvoxCameraLevelTransitionGeneration());
    if(value!=old){log("[MISSION-ID] "+value);old=value;}
    if(s.levelProgress.armed&&s.levelProgress.verifiedMapKey.empty()&&mission>=0
        &&s.levelRecordStartGeneration==KharvoxCameraLevelTransitionGeneration())
        s.levelProgress.verifiedMapKey=kharvox::kCampaignMissions[mission].key;
    else if(s.levelProgress.armed&&mission>=0&&!s.levelProgress.verifiedMapKey.empty()
        &&s.levelProgress.verifiedMapKey!=kharvox::kCampaignMissions[mission].key){
        s.levelProgress.verifiedMapKey.clear();
        s.levelRecordStartGeneration=0; // never assign a different mission to this attempt
        log("[LEVEL-STATS] mission changed during attempt; ranking disabled");
    }
}
