#pragma once
#include "stdafx.h"

// #+# Временно ставим здесь цвета, потом нормально что-то с ними надо будет придумать
constexpr u32 GREEN_COLOR = 0xff00ff4c;
constexpr u32 RED_COLOR = 0xffff0000;
constexpr u32 WHITE_COLOR = 0xffffffff;
constexpr u32 GRAY_COLOR = 0xff8a8a8a;

inline LPCSTR _imm_infection_name[] = {"radiation_infection", "biological_infection", "psi_infection", "temperature_infection", "cold_infection"};

inline LPCSTR _imm_char_names[] = {
    "char_jivuchest",           "char_temperature",   "char_gorenie",           "char_blast_defence", "char_power",          "char_weight",         "char_bio_v",
    "char_psi_defence",         "char_react_on_elec", "char_health_v",          "char_power_v",       "char_bullet_defence", "char_wound_v",        "char_wound_defence",
    "char_radiation_v",         "char_run_speed",     "char_move_speed",        "char_fire_defence",  "char_recoil",         "char_mutant_defence", "char_react_on_mutant",
    "char_electro_defence",     "char_heal_power",    "char_bio_defence",       "char_react_on_chem", "char_stoykost",       "char_perioud_heal",   "char_react_on_fire",
    "char_temperature_defence", "char_psi_defence",   "char_radiation_defence", "char_pokachivanie"};



enum class Rank : u8
{
    jimmy, // отмычка
    newbie,
    stalker,
    veteran,
    master,
    legend
};

inline Rank ParseRank(const shared_str& str)
{
    static const xr_map<shared_str, Rank> m_rank = {{"jimmy", Rank::jimmy},     {"newbie", Rank::newbie}, {"stalker", Rank::stalker},
                                                    {"veteran", Rank::veteran}, {"item_master", Rank::master}, {"legend", Rank::legend}};

    auto it = m_rank.find(str);
    if (it != m_rank.end())
    {
        return it->second;
    }

    return Rank::jimmy;
}

inline u32 GetRankColor(Rank rank)
{
    switch (rank)
    {
    case Rank::jimmy: return WHITE_COLOR;
    case Rank::newbie: return 0xff54ff5a;
    case Rank::stalker: return 0xff3035d1;
    case Rank::veteran: return 0xffc630d1;
    case Rank::master: return 0xffdb3535;
    case Rank::legend: return 0xffdbc835;
    default: return WHITE_COLOR;
    }
}

enum class AfRarity : u8
{
    ordinary,
    unusual,
    special,
    rare,
    exceptional,
    legendary,
    uniqe
};

inline AfRarity ParseRarity(const shared_str& str)
{
    static const xr_map<shared_str, AfRarity> m_rarity = {{"ordinary", AfRarity::ordinary}, {"unusual", AfRarity::unusual},         {"special", AfRarity::special},
                                                          {"rare", AfRarity::rare},         {"exceptional", AfRarity::exceptional}, {"legendary", AfRarity::legendary},
                                                          {"uniqe", AfRarity::uniqe}};

    auto it = m_rarity.find(str);
    if (it != m_rarity.end())
    {
        return it->second;
    }

    return AfRarity::ordinary;
}

inline u32 GetRarityColor(AfRarity rarity)
{
    switch (rarity)
    {
    case AfRarity::ordinary: return WHITE_COLOR;
    case AfRarity::unusual: return 0xff54ff5a;
    case AfRarity::special: return 0xff3035d1;
    case AfRarity::rare: return 0xffc630d1;
    case AfRarity::exceptional: return 0xffdb3535;
    case AfRarity::legendary: return 0xffdbc835;
    default: return WHITE_COLOR;
    }
}

template <typename T>
inline shared_str ValueToString(const T& value)
{
    std::ostringstream stream;

    if constexpr (std::is_floating_point_v<T>)
        stream << std::setprecision(6) << std::defaultfloat;

    stream << value;

    return shared_str(stream.str().c_str());
}

inline shared_str FloatToStrPerc(const float value)
{ 
    std::string res; 
    res += ValueToString(value * 100);
    res += "%";

    return res.c_str();
}