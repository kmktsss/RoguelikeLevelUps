class LearnPerkHook
{
public:
    static void Hook();

private:
    static void LearnPerk(RE::StatsMenu* a1);
    static void ShowLearnPerkMessageBox();

    static inline REL::Relocation<decltype(LearnPerk)> _LearnPerk;
};