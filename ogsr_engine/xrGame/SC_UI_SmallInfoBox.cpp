#pragma once
#include "stdafx.h"
#include "SC_UI_SmallInfoBox.h"
#include "ui/UIXmlInit.h"
#include "SC_UI_Utils.h"
#include "string_table.h"
#include "ui/UIScrollView.h"
#include "Container.h"
#include "SSCArtefactInfo.h"
#include "ui/UIInventoryWnd.h"
#include "HUDManager.h"
#include "UIGameSP.h"

#define ITEM_SMALL_INFOBOX "ui_sc_small_info_box.xml"



CUIItemSmallInfoBox::CUIItemSmallInfoBox()
{
    inherited::Show(false);
}

CUIItemSmallInfoBox::~CUIItemSmallInfoBox()
{
    m_size_y = 0.f;
    m_item = nullptr;
};

void CUIItemSmallInfoBox::Init()
{
    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_SMALL_INFOBOX);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);

    CUIXmlInit xml_init;

    xml_init.InitWindow(uiXml, "main", 0, this);

    AttachChild(&UI_back);
    xml_init.InitStatic(uiXml, "back", 0, &UI_back);

    AttachChild(&UI_gray_square);
    xml_init.InitStatic(uiXml, "gray_square", 0, &UI_gray_square);

    AttachChild(&UI_rankSquare);
    xml_init.InitStatic(uiXml, "rank_square", 0, &UI_rankSquare);

    m_stats_scroll = xr_new<CUIScrollView>();
    UI_back.AttachChild(m_stats_scroll);
    m_stats_scroll->SetAutoDelete(true);
    xml_init.InitScrollView(uiXml, "scroll", 0, m_stats_scroll);
}

void CUIItemSmallInfoBox::SetCommonInfo(CInventoryItem* item)
{
    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_SMALL_INFOBOX);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);

    Rank rank = ParseRank(item->m_ItemRank);
    u32 rank_color = GetRankColor(rank);
    shared_str item_name = item->Name();
    shared_str item_personal = "sc_st_item_is_personal"; // наверное лучше всего будет флагами сделать персональность обьекта

    auto* common_group = xr_new<CUIItemInfoGroup>();
    common_group->Init(uiXml, "group", 0);
    common_group->SetAutoDelete(true);

    UI_main_group.AddGroup(EItemInfoCommonGroup, common_group);

    UI_rankSquare.SetColor(rank_color);

    auto name_static = common_group->AddRow(uiXml, "group", item_name.c_str(), "");
    auto is_pesronal_static = common_group->AddRow(uiXml, "group", *CStringTable().translate(item_personal.c_str()), "");

    name_static->SetNameColor(rank_color);
    is_pesronal_static->SetNameColor(GRAY_COLOR);

    common_group->RecalculateLayout();

    m_size_y += common_group->GetHeight() + 5.f;
    UI_rankSquare.SetHeight(common_group->GetHeight());

    m_stats_scroll->AddWindow(common_group, true);
}

//Надо будет сделать распарс инфы, а не 2 разные функции
void CUIItemSmallInfoBox::SetCommonInfo(SArtefactInfo* info)
{
    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_SMALL_INFOBOX);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);


    Rank rank = ParseRank(pSettings->r_string(info->section, "item_rank"));
    u32 rank_color = GetRankColor(rank);
    shared_str item_name = *CStringTable().translate(pSettings->r_string(info->section, "inv_name"));
    shared_str item_personal = "sc_st_item_is_personal";

    auto* common_group = xr_new<CUIItemInfoGroup>();
    common_group->Init(uiXml, "group", 0);
    common_group->SetAutoDelete(true);

    UI_main_group.AddGroup(EItemInfoCommonGroup, common_group);

    UI_rankSquare.SetColor(rank_color);

    auto name_static = common_group->AddRow(uiXml, "group", item_name.c_str(), "");
    auto is_personal_static = common_group->AddRow(uiXml, "group", *CStringTable().translate(item_personal.c_str()), "");

    name_static->SetNameColor(rank_color);
    is_personal_static->SetNameColor(GRAY_COLOR);

    common_group->RecalculateLayout();

    m_size_y += common_group->GetHeight() + 5.f;
    UI_rankSquare.SetHeight(common_group->GetHeight());
    m_stats_scroll->AddWindow(common_group, true);
}

void CUIItemSmallInfoBox::ClearCommonInfo()
{ 
    auto wnd = UI_main_group.GetGroup(EItemInfoCommonGroup);
    CUIItemInfoGroup* group = smart_cast<CUIItemInfoGroup*>(wnd);

    UI_rankSquare.SetColor(WHITE_COLOR);

    //Тут вылет происходит по какой-то причине, скорее всего окна нет
    group->ClearAllRows();
    UI_main_group.RemoveGroup(EItemInfoCommonGroup);
    m_stats_scroll->RemoveWindow(group);
    group->DetachFromParent();
}

void CUIItemSmallInfoBox::ClearAfInfo() 
{ 
    //цена
    CUIWindow* price_wnd = UI_main_group.GetGroup(eInfoPrice);
    if (price_wnd)
    {
        CUIItemInfoGroup* price_group = smart_cast<CUIItemInfoGroup*>(price_wnd);
        if (price_group)
            price_group->ClearAllRows();

        UI_main_group.RemoveGroup(eInfoPrice);
        m_stats_scroll->RemoveWindow(price_wnd);
        price_wnd->DetachFromParent();
    }


    //редкость
    CUIWindow* rarity_wnd = UI_main_group.GetGroup(eInfoArtRare);
    if (rarity_wnd)
    {
        CUIItemInfoGroup* rarity_group = smart_cast<CUIItemInfoGroup*>(rarity_wnd);
        if (rarity_group)
            rarity_group->ClearAllRows();

        UI_main_group.RemoveGroup(eInfoArtRare);
        m_stats_scroll->RemoveWindow(rarity_wnd);
        rarity_wnd->DetachFromParent();

    }


    // общая инфа об арте
    CUIWindow* common_wnd = UI_main_group.GetGroup(eInfoArtCommon);
    if (common_wnd)
    {
        CUIItemInfoGroup* common_group = smart_cast<CUIItemInfoGroup*>(common_wnd);
        if (common_group)
            common_group->ClearAllRows();

        UI_main_group.RemoveGroup(eInfoArtCommon);
        m_stats_scroll->RemoveWindow(common_wnd);
        common_wnd->DetachFromParent();

    }
}

void CUIItemSmallInfoBox::ClearContainerInfo()
{
    // сабкласс
    CUIWindow* subclass_wnd = UI_main_group.GetGroup(eInfoSubclass);
    if (subclass_wnd)
    {
        CUIItemInfoGroup* subclass_group = smart_cast<CUIItemInfoGroup*>(subclass_wnd);
        if (subclass_group)
            subclass_group->ClearAllRows();

        UI_main_group.RemoveGroup(eInfoSubclass);
        m_stats_scroll->RemoveWindow(subclass_wnd);
        subclass_wnd->DetachFromParent();
    }
    // общая инфа
    CUIWindow* common_cont = UI_main_group.GetGroup(eInfoContCommon);
    if (common_cont)
    {
        CUIItemInfoGroup* common_group = smart_cast<CUIItemInfoGroup*>(common_cont);
        if (common_group)
            common_group->ClearAllRows();

        UI_main_group.RemoveGroup(eInfoContCommon);
        m_stats_scroll->RemoveWindow(common_cont);
        common_cont->DetachFromParent();
    }

    // инфа о заражениях
    CUIWindow* cont_inf = UI_main_group.GetGroup(EItemInfoContainerInfectionGroup);
    if (cont_inf)
    {
        CUIItemInfoGroup* cont_inf_group = smart_cast<CUIItemInfoGroup*>(cont_inf);
        if (cont_inf_group)
            cont_inf_group->ClearAllRows();

        UI_main_group.RemoveGroup(EItemInfoContainerInfectionGroup);
        m_stats_scroll->RemoveWindow(cont_inf);
        cont_inf->DetachFromParent();
    }

    // инфа о артефактах
    CUIWindow* art_wnd = UI_main_group.GetGroup(EItemInfoArtefactGroup);
    if (art_wnd)
    {
        CUIItemInfoGroup* art_group = smart_cast<CUIItemInfoGroup*>(art_wnd);
        if (art_group)
            art_group->ClearAllRows();

        UI_main_group.RemoveGroup(EItemInfoArtefactGroup);
        m_stats_scroll->RemoveWindow(art_wnd);
        art_wnd->DetachFromParent();
    }
    // инфа о характеристиках
    CUIWindow* char_wnd = UI_main_group.GetGroup(EItemInfoContainerCharGroup);
    if (char_wnd)
    {
        CUIItemInfoGroup* char_group = smart_cast<CUIItemInfoGroup*>(char_wnd);
        if (char_group)
            char_group->ClearAllRows();

        UI_main_group.RemoveGroup(EItemInfoContainerCharGroup);
        m_stats_scroll->RemoveWindow(char_wnd);
        char_wnd->DetachFromParent();
    }
}

void CUIItemSmallInfoBox::Show() 
{
    inherited::Show(true);

    AdjustHeight();
    m_stats_scroll->ForceUpdate();

    SetPosition();
}

void CUIItemSmallInfoBox::ShowByInfo(SArtefactInfo* info) 
{ 
    ClearContainerInfo();
    ClearAfInfo();

    SetCommonInfo(info);
    SetAfInfo(info);

    Show();
}

void CUIItemSmallInfoBox::ShowByItem(CInventoryItem* item)
{
    ClearContainerInfo();
    ClearAfInfo();

    if (!item)
        return;


    m_item = item;

    SetCommonInfo(item);
    if (smart_cast<CArtefact*>(item))
        SetAfInfo(item);
    else if (smart_cast<CSCArtefactContainer*>(item))
        SetContainerInfo(item);

    Show();
}


void CUIItemSmallInfoBox::Hide()
{
    inherited::Show(false);
    ClearCommonInfo();
    ClearAfInfo();
    ClearContainerInfo();
    m_size_y = 0.f;
    m_item = nullptr;
}

#include "ui/UICellCustomItems.h"
#include "ui/UICellItem.h"
void CUIItemSmallInfoBox::SetPosition()
{

    if (m_item)
    {
        // Fvector2 cell_size = wnd->m_pCurrentCellItem->GetWndSize();
        Fvector2 cell_size = m_item->m_cell_item->GetWndSize();
        Fvector2 rp;
        m_item->m_cell_item->GetAbsolutePos(rp);
        // wnd->m_pCurrentCellItem->GetAbsolutePos(rp);

        float _x = rp.x + cell_size.x + 2.f;
        float _y = rp.y;

        // u32 w = 1024;
        u32 h = 768;

        SetWndPos(_x, _y);

        if (GetHeight() + _y > h)
            SetWndPos(_x, h - GetHeight());
    }
    else
    {
        float _x = GetParent()->GetMousePosX();
        float _y = GetParent()->GetMousePosY();

        SetWndPos(_x + 50.f, _y);
    }

}

void CUIItemSmallInfoBox::AdjustHeight() 
{ 
    SetHeight(m_size_y + 40);
    UI_back.SetHeight(m_size_y + 40);
    m_stats_scroll->SetHeight(m_size_y + 20.f);
    UI_gray_square.SetHeight(m_size_y + 40);
}

//Честно говоря пиздец какой-то, но пока лучшего варианта не придумал с учетом что каждый предмет имеет свои характеристики. Мб потом получше что придумаю
void CUIItemSmallInfoBox::SetAfInfo(CInventoryItem* item)
{
    if (!item)
        return;

    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_SMALL_INFOBOX);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);


    CArtefact* obj = smart_cast<CArtefact*>(item);

    // цена артефакта
    auto* price_group = xr_new<CUIItemInfoGroup>();
    price_group->Init(uiXml, "group", 0);
    price_group->SetAutoDelete(true);

    UI_main_group.AddGroup(eInfoPrice, price_group);
    m_stats_scroll->AddWindow(price_group, true);

    u32 af_price = pSettings->r_u32(obj->cNameSect(), "cost");
    auto price_row = price_group->AddRow(uiXml, "group", *CStringTable().translate("sc_st_item_price"), ValueToString(af_price).c_str());
    price_row->SetNameColor(GRAY_COLOR);
    price_row->SetValueColor(WHITE_COLOR);


    price_group->RecalculateLayout();

    m_size_y += price_group->GetHeight() + 5.f;

    // редкость артефакта
    auto* rarity_group = xr_new<CUIItemInfoGroup>();
    rarity_group->Init(uiXml, "group", 0);
    rarity_group->SetAutoDelete(true);

    UI_main_group.AddGroup(eInfoArtRare, rarity_group);
    m_stats_scroll->AddWindow(rarity_group, true);

    shared_str af_rarity = item->GetItemRank();
    Rank af_rank = ParseRank(af_rarity);
    float af_power = obj->m_artefact_power;
    std::string af_rarity_str;
    af_rarity_str += "sc_";
    af_rarity_str += af_rarity;

    auto rarity_row = rarity_group->AddRow(uiXml, "group", *CStringTable().translate(af_rarity_str.c_str()), ValueToString(af_power).c_str());
    rarity_row->SetNameColor(GetRankColor(af_rank));
    rarity_row->SetValueColor(GetRankColor(af_rank));


    rarity_group->RecalculateLayout();

    m_size_y += rarity_group->GetHeight() + 5.f;
    // общая информация артефакта
    auto* common_af_info = xr_new<CUIItemInfoGroup>();
    common_af_info->Init(uiXml, "group", 0);
    common_af_info->SetAutoDelete(true);

    UI_main_group.AddGroup(eInfoArtCommon, common_af_info);
    m_stats_scroll->AddWindow(common_af_info, true);


    float af_cond = item->GetCondition();
    std::string af_cond_str;
    af_cond_str += ValueToString(af_cond * 100);
    af_cond_str += "%";

    auto af_newest_row = common_af_info->AddRow(uiXml, "group", *CStringTable().translate("sc_st_af_newest"), "III");
    auto af_cond_row = common_af_info->AddRow(uiXml, "group", *CStringTable().translate("sc_st_af_condition"), af_cond_str.c_str());
    auto af_max_cond_row = common_af_info->AddRow(uiXml, "group", *CStringTable().translate("sc_st_af_max_cond"), "100%");

    af_newest_row->SetNameColor(GRAY_COLOR);
    af_newest_row->SetValueColor(WHITE_COLOR);

    af_cond_row->SetNameColor(GRAY_COLOR);
    af_cond_row->SetValueColor(WHITE_COLOR);

    af_max_cond_row->SetNameColor(GRAY_COLOR);
    af_max_cond_row->SetValueColor(WHITE_COLOR);


    common_af_info->RecalculateLayout();

    m_size_y += common_af_info->GetHeight() + 5.f;
}

void CUIItemSmallInfoBox::SetAfInfo(SArtefactInfo* info)
{
    if (!info)
        return;

    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_SMALL_INFOBOX);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);


    // цена артефакта
    auto* price_group = xr_new<CUIItemInfoGroup>();
    price_group->Init(uiXml, "group", 0);
    price_group->SetAutoDelete(true);

    UI_main_group.AddGroup(eInfoPrice, price_group);
    m_stats_scroll->AddWindow(price_group, true);

    u32 af_price = pSettings->r_u32(info->section, "cost");
    auto price_row = price_group->AddRow(uiXml, "group", *CStringTable().translate("sc_st_item_price"), ValueToString(af_price).c_str());
    price_row->SetNameColor(GRAY_COLOR);
    price_row->SetValueColor(WHITE_COLOR);

    price_group->RecalculateLayout();

    m_size_y += price_group->GetHeight() + 5.f;

    // редкость артефакта
    auto* rarity_group = xr_new<CUIItemInfoGroup>();
    rarity_group->Init(uiXml, "group", 0);
    rarity_group->SetAutoDelete(true);

    UI_main_group.AddGroup(eInfoArtRare, rarity_group);
    m_stats_scroll->AddWindow(rarity_group, true);

    shared_str af_rarity = pSettings->r_string(info->section, "item_rank");
    Rank af_rank = ParseRank(af_rarity);
    float af_power = info->artefact_power;
    std::string af_rarity_str;
    af_rarity_str += "sc_";
    af_rarity_str += af_rarity;

    auto rarity_row = rarity_group->AddRow(uiXml, "group", *CStringTable().translate(af_rarity_str.c_str()), ValueToString(af_power).c_str());
    rarity_row->SetNameColor(GetRankColor(af_rank));
    rarity_row->SetValueColor(GetRankColor(af_rank));

    rarity_group->RecalculateLayout();

    m_size_y += rarity_group->GetHeight() + 5.f;
    // общая информация артефакта
    auto* common_af_info = xr_new<CUIItemInfoGroup>();
    common_af_info->Init(uiXml, "group", 0);
    common_af_info->SetAutoDelete(true);

    UI_main_group.AddGroup(eInfoArtCommon, common_af_info);
    m_stats_scroll->AddWindow(common_af_info, true);

    float af_cond = 1.f;
    std::string af_cond_str;
    af_cond_str += ValueToString(af_cond * 100);
    af_cond_str += "%";

    auto af_newest_row = common_af_info->AddRow(uiXml, "group", *CStringTable().translate("sc_st_af_newest"), "III");
    auto af_cond_row = common_af_info->AddRow(uiXml, "group", *CStringTable().translate("sc_st_af_condition"), af_cond_str.c_str());
    auto af_max_cond_row = common_af_info->AddRow(uiXml, "group", *CStringTable().translate("sc_st_af_max_cond"), "100%");

    af_newest_row->SetNameColor(GRAY_COLOR);
    af_newest_row->SetValueColor(WHITE_COLOR);

    af_cond_row->SetNameColor(GRAY_COLOR);
    af_cond_row->SetValueColor(WHITE_COLOR);

    af_max_cond_row->SetNameColor(GRAY_COLOR);
    af_max_cond_row->SetValueColor(WHITE_COLOR);


    common_af_info->RecalculateLayout();

    m_size_y += common_af_info->GetHeight() + 5.f;
}

void CUIItemSmallInfoBox::SetContainerInfo(CInventoryItem* item)
{
    if (!item)
        return;

    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_SMALL_INFOBOX);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);

    CSCArtefactContainer* obj = smart_cast<CSCArtefactContainer*>(item);
    if (!obj)
        return;

    //Сабкласс предмета
    auto* item_subclass = xr_new<CUIItemInfoGroup>();
    item_subclass->Init(uiXml, "group", 0);
    item_subclass->SetAutoDelete(true);

    UI_main_group.AddGroup(eInfoSubclass, item_subclass);
    m_stats_scroll->AddWindow(item_subclass, true);

    shared_str cont_subclass = item->m_ItemSubclass;
    auto subcluss_row = item_subclass->AddRow(uiXml, "group", *CStringTable().translate(cont_subclass), "");
    subcluss_row->SetNameColor(WHITE_COLOR);


    item_subclass->RecalculateLayout();
    m_size_y += item_subclass->GetHeight() + 5.f;

    //общая инфа о контейнер
    auto* cont_common_group = xr_new<CUIItemInfoGroup>();
    cont_common_group->Init(uiXml, "group", 0);
    cont_common_group->SetAutoDelete(true);

    UI_main_group.AddGroup(eInfoContCommon, cont_common_group);
    m_stats_scroll->AddWindow(cont_common_group, true);

    float cont_defence = obj->GetContainerDefence();
    float cont_effect = obj->GetContainerEffective();
    u32 max_cont_size = static_cast<u32>(obj->GetContainerArtSlots());
    u32 cont_size = obj->GetSize();

    std::string cont_size_res;
    cont_size_res += ValueToString(cont_size);
    cont_size_res += "/";
    cont_size_res += ValueToString(max_cont_size);
    //Бляяяя надо разобраться как юзать изменение текста, это просто пиздец какой-то
    auto cont_def_row = cont_common_group->AddRow(uiXml, "group", *CStringTable().translate("sc_st_cont_defence"), FloatToStrPerc(cont_defence * 0.01f).c_str());
    auto cont_effect_row = cont_common_group->AddRow(uiXml, "group", *CStringTable().translate("sc_st_cont_effect"), FloatToStrPerc(cont_effect * 0.01f).c_str());
    auto cont_size_row = cont_common_group->AddRow(uiXml, "group", *CStringTable().translate("sc_st_cont_slots"), cont_size_res.c_str());

    cont_def_row->SetNameColor(GRAY_COLOR);
    cont_def_row->SetValueColor(WHITE_COLOR);

    cont_effect_row->SetNameColor(GRAY_COLOR);
    cont_effect_row->SetValueColor(WHITE_COLOR);

    cont_size_row->SetNameColor(GRAY_COLOR);
    cont_size_row->SetValueColor(WHITE_COLOR);


    cont_common_group->RecalculateLayout();
    m_size_y += cont_common_group->GetHeight() + 5.f;
    //Информация о заражениях
    auto* cont_inf_def = xr_new<CUIItemInfoGroup>();
    cont_inf_def->Init(uiXml, "group", 0);
    cont_inf_def->SetAutoDelete(true);

    UI_main_group.AddGroup(EItemInfoContainerInfectionGroup, cont_inf_def);
    m_stats_scroll->AddWindow(cont_inf_def, true);

    for (int i = ERadiation_inf; i < EInfectionMax; ++i)
    {
        EInfection type = static_cast<EInfection>(i);
        const float* pValue = obj->GetInfection(type);
        if (!pValue)
            continue;

        std::string res;
        //res += "%c[green]";
        res += " 0";
        //res += "%c[default]";
        res += " /";
        res += ValueToString(*pValue);

        auto* inf_row = cont_inf_def->AddRow(uiXml, "group", *CStringTable().translate(_imm_infection_name[i]), res.c_str());
        inf_row->SetNameColor(GRAY_COLOR);
        inf_row->AdjsutHeight();
    }
    

    cont_inf_def->RecalculateLayout();
    m_size_y += cont_inf_def->GetHeight() + 5.f;

    //Информация об артефактах внутри


    if (obj->GetSize() > 0)
    {
        auto* art_group = xr_new<CUIItemInfoGroup>();
        art_group->Init(uiXml, "group", 0);
        art_group->SetAutoDelete(true);

        UI_main_group.AddGroup(EItemInfoArtefactGroup, art_group);
        m_stats_scroll->AddWindow(art_group, true);

        for (u32 i = 0; i != obj->GetSize(); ++i)
        {
            SArtefactInfo info = obj->GetArtefactInfo(i);
            float af_cond = info.artefact_cond;
            u32 af_upgrade = info.artefact_upgrade;
            shared_str sec = info.section;

            shared_str af_name = pSettings->r_string(sec, "inv_name");
            std::string name_res;
            name_res += *CStringTable().translate(af_name);
            if (af_upgrade > 0)
            {
                name_res += " | +";
                name_res += ValueToString(af_upgrade);
            }

            auto af_row = art_group->AddRow(uiXml, "group");
            af_row->SetName(name_res.c_str());
            af_row->SetValue(FloatToStrPerc(af_cond).c_str());

            Rank rank = ParseRank(pSettings->r_string(sec, "item_rank"));
            af_row->SetNameColor(GetRankColor(rank));
            af_row->SetValueColor(GetRankColor(rank));

            af_row->AdjsutHeight();
        }

        art_group->RecalculateLayout();
        m_size_y += art_group->GetHeight() + 5.f;
    }

    //Информация об характеристиках конта
    auto* cont_chars = xr_new<CUIItemInfoGroup>();
    cont_chars->Init(uiXml, "group", 0);
    cont_chars->SetAutoDelete(true);
    UI_main_group.AddGroup(EItemInfoContainerCharGroup, cont_chars);
    m_stats_scroll->AddWindow(cont_chars, true);

    auto* final_char_str = cont_chars->AddRow(uiXml, "group");
    final_char_str->SetName(*CStringTable().translate("sc_final_char_string"));
    final_char_str->SetNameColor(GRAY_COLOR);
    final_char_str->SetValue("");

    for (int i = EJivuchest; i < EItemCharMax; ++i)
    {
        EItemChar type = static_cast<EItemChar>(i);
        const float* value = obj->GetChar(type);
        if (!value)
            continue;

        shared_str str = ValueToString(*value).c_str();

        auto row = cont_chars->AddRow(uiXml, "group", *CStringTable().translate(_imm_char_names[i]), str.c_str());

        if (*value >= 0)
        {
            row->SetNameColor(GREEN_COLOR);
            row->SetValueColor(GREEN_COLOR);
        }
        else
        {
            row->SetNameColor(RED_COLOR);
            row->SetValueColor(RED_COLOR);
        }
        row->AdjsutHeight();
    }

    cont_chars->RecalculateLayout();
    m_size_y += cont_chars->GetHeight() + 5.f;
}

void CUIItemSmallInfoBox::SetWeaponInfo()
{
    if (!m_item)
        return;

    CUIXml uiXml;
    bool xml_result = uiXml.Init(CONFIG_PATH, UI_PATH, ITEM_SMALL_INFOBOX);
    R_ASSERT3(xml_result, " file parsing error ", uiXml.m_xml_file_name);

    CGameObject* obj = smart_cast<CGameObject*>(m_item);


    if (pSettings->line_exist(obj->cNameSect().c_str(), "speed_debuff"))
    {
        // Итоговые характеристики оружия
        auto* chars_group = xr_new<CUIItemInfoGroup>();
        chars_group->Init(uiXml, "group", 0);
        chars_group->SetAutoDelete(true);

        UI_main_group.AddGroup(eInfoChars, chars_group);
        m_stats_scroll->AddWindow(chars_group, true);
        auto row = chars_group->AddRow(uiXml, "group", "", "");

        std::string res;
        float value = pSettings->r_float(obj->cNameSect(), "speed_debuff");

        res += ValueToString(value);
        res += "%";

        row->SetName(*CStringTable().translate("st_speed_weap_debuff"));
        row->SetValue(res.c_str());

        if (value > 0.f)
        {
            row->SetNameColor(GREEN_COLOR);
            row->SetValueColor(GREEN_COLOR);
        }
        else
        {
            row->SetNameColor(RED_COLOR);
            row->SetValueColor(RED_COLOR);
        }
    }
    
    {
        auto* weap_chars = xr_new<CUIItemInfoGroup>();
        weap_chars->Init(uiXml, "group", 0);
        weap_chars->SetAutoDelete(true);

        UI_main_group.AddGroup(eWeaponChars, weap_chars);
       // m_stats_scroll->AddWindow(weap_chars);

        
    }


}