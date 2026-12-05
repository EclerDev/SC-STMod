#pragma once
#include "ui/UIWindow.h"
#include "ui/UIXmlInit.h"
#include "ui/UI3tButton.h"
#include "ui/UIButton.h"
#include "Artifact.h"

enum EItemInfoGroup
{
    //Общая информация осмотра
    EItemInfoCommonGroup,
    //Инфо о контейнере в осмотре
    EItemInfoContainerGroup,
    //Инфа о заражениях в осмотре
    EItemInfoContainerInfectionGroup,
    //инфа о характеристиках в осмотре
    EItemInfoContainerCharGroup,
    //описание предмета в осмотре
    EItemInfoDescriptionGroup,
    //инфа об артефактах в осмотре
    EItemInfoArtefactGroup,

    // используется ли в крафтах
    eInfoCrafting,
    // способ получения
    eInfoHowGet,
    // цена предмета
    eInfoPrice,
    // сабкласс
    eInfoSubclass,
    // description
    eInfoDescription,
    // данные контейнера
    eInfoContCommon,
    eInfoContInfection,
    eInfoContFinalChar,
    eInfoContArts,
    // данные артефакта
    eInfoArtRare,
    eInfoArtCommon,
    eInfoArtChars,
    //общие характеристики предмета
    eInfoChars,
    eWeaponChars,
    eOutFitChars,
    eAttachChars,

    EItemInfoGroupMax
};

enum EItemCommonInfo
{
    EitemInfoCommonName,
    EItemInfoCommonRank,
    EItemInfoCommonClass,
    EItemInfoCommonOwner,
    EItemInfoCommonWeight,
    EItemInfoCommonIsPersonal,
    EItemCommonInfoMax
};

enum EItemInfoContainer
{
    EItemInfoContainerType,
    EItemInfoContainerDefence,
    EItemInfoContainerEffect,
    EItemInfoContainerSlots,
    EItemInfoContainerMax
};

enum EItemInfoArtefacts : u8
{
    EItemInfoArtefactsArtefactText,
    EItemInfoArtefactsItem
};

enum EInfection
{
    ERadiation_inf,
    EBiological_inf,
    EPsi_inf,
    ETemperature_inf,
    ECold_inf,
    EInfectionMax
};

enum EItemChar
{
    EJivuchest,
    ETemperature,
    EGorenie,
    EBlastDefence,
    EPower,
    EWeight,
    EBioV,
    EPsidefence,
    EReactOnElec,
    EHealthV,
    EPowerV,
    EBulletDefence,
    EWoundV,
    EWoundDefence,
    ERadiationV,
    ERunSpeed,
    EMoveSpeed,
    EFireDefence,
    ERecoil,
    EMutantDefence,
    EReactOnMutant,
    EElectroDefence,
    EHealPower,
    EBioDefence,
    EReactOnChem,
    ESkoykost,
    EPerioudHeal,
    EReactOnFire,
    ETempDefence,
    EPsiDefence,
    ERadiationDefence,
    EPokachivanie,
    EItemCharMax
};


namespace ItemChar
{
struct SItemCharValue
{
    float value = 0.f;
    bool exist = false;
};

typedef svector<SItemCharValue, EItemChar::EItemCharMax> ItemCharVector;
typedef svector<SItemCharValue, EInfection::EInfectionMax> ItemInfectionVector;
}; // namespace ItemChar

class CItemChar
{
public:
    CItemChar();
    virtual ~CItemChar() {};

    virtual void LoadChar(LPCSTR section, CInifile* ini_file);

    float* GetChar(EItemChar char_type);
    virtual void AffectChar(float value, EItemChar char_type) {};
    bool IsCharExist();


protected:
    ItemChar::ItemCharVector m_char_types;

public:
    const ItemChar::ItemCharVector& characteristc() const { return m_char_types; }
    virtual CItemChar* cast_char_types() { return this; }
};

class CItemInfection
{
public:
    CItemInfection();
    virtual ~CItemInfection() {};

    virtual void LoadInfection(LPCSTR section, CInifile* ini_file);
    bool IsInfectionExist();

    float* GetInfection(EInfection infection_type);

protected:
    ItemChar::ItemInfectionVector m_infection_types;

public:
    const ItemChar::ItemInfectionVector& infection() const { return m_infection_types; }
    CItemInfection* cast_infection_types() { return this; }
};



//Окно с названием и параметром
class CUIItemInfoRow : public CUIWindow
{
    using inherited = CUIWindow;

public:
    CUIItemInfoRow();
    virtual ~CUIItemInfoRow() = default;

    void Init(CUIXml& xml, LPCSTR path, int index = 0);

    void SetName(LPCSTR name);
    void SetValue(LPCSTR value);

    void SetNameColor(u32 color);
    void SetValueColor(u32 color);
    void SetBackColor(u32 color);

    void EnableHighlight() { m_highlight = true; };
    void DisableHighlight() { m_highlight = false; };

    void SetHightLightColor(u32 color);
    void AdjsutHeight();

private:
    CUIStatic* m_name = nullptr;
    CUIStatic* m_value = nullptr;
    CUIStatic* m_back = nullptr;

    u32 highlight_color;
    bool m_highlight; 
};

//Окно с только навзванием под вопросиком


//Разделительная линия так как использоваться будет часто
class CUIItemInfoSeparator : public CUIWindow
{
    using inherited = CUIWindow;

public:
    CUIItemInfoSeparator() {};
    virtual ~CUIItemInfoSeparator() = default;

    void Init(CUIXml& xml, LPCSTR path, int index = 0);
    void SetSeparatorColor(u32 color) { m_line->SetColor(color); };

    void CentrilizeLine();

private:
    CUIStatic* m_line = nullptr;

};

//Кнопка-надпись. Как например "база для получения"
class CUIItemInfoRowButton : public CUIItemInfoRow
{
    using inherited = CUIItemInfoRow;

public:
    CUIItemInfoRowButton() {};
    virtual ~CUIItemInfoRowButton() {};

    void Init(CUIXml& xml, LPCSTR path, int index = 0);

private:
    CUIStatic* m_line = nullptr;
};


class CUIItemInfoGroup : public CUIWindow
{
    ;
    using inherited = CUIWindow;

public: 
    CUIItemInfoGroup() = default;
    virtual ~CUIItemInfoGroup() { ClearAllRows(); };


    void Init(CUIXml& xml, LPCSTR path, int index)
    {
        CUIXmlInit xml_init;
        xml_init.InitWindow(xml, path, index, this);
    }
    
    CUIItemInfoRow* AddRow(CUIXml& xml, LPCSTR path) 
    {
        auto* wnd = xr_new<CUIItemInfoRow>();
        wnd->SetAutoDelete(true);

        wnd->Init(xml, path);

        wnd->SetWndPos(Fvector2(0.0f, m_next_y));

        AttachChild(wnd);

        m_next_y += wnd->GetWndSize().y + 2.0f;
        SetWndSize(Fvector2(GetWndSize().x, m_next_y));

        m_elements.push_back(wnd);
        return wnd;
    };
    CUIItemInfoRow* AddRow(CUIXml& xml, LPCSTR path, LPCSTR name, LPCSTR value)
    {
        auto* wnd = xr_new<CUIItemInfoRow>();
        wnd->SetAutoDelete(true);

        wnd->Init(xml, path);
        wnd->SetName(name);
        wnd->SetValue(value);

        wnd->SetWndPos(Fvector2(0.0f, m_next_y));

        AttachChild(wnd);

        m_next_y += wnd->GetWndSize().y + 2.0f;
        SetWndSize(Fvector2(GetWndSize().x, m_next_y));

        m_elements.push_back(wnd);

        return wnd;
    };
    CUIItemInfoSeparator* AddSeparator(CUIXml& xml, LPCSTR path, bool centr)
    {
        auto* wnd = xr_new<CUIItemInfoSeparator>();
        wnd->SetAutoDelete(true);

        wnd->Init(xml, path);

        if (centr)
            wnd->CentrilizeLine();

        wnd->SetWndPos(Fvector2(0.0f, m_next_y));

        AttachChild(wnd);
        m_elements.push_back(wnd);

        m_next_y += wnd->GetWndSize().y + 2.0f;

        SetWndSize(Fvector2(GetWndSize().x, m_next_y));

        return wnd;
    };
    void ClearAllRows()
    {
        for (auto& element : m_elements)
        {
            DetachChild(element);
        }
        m_elements.clear();
        m_next_y = 0.0f;
        SetWndSize(Fvector2(GetWndSize().x, 0.0f));
    }
    void RecalculateLayout()
    {
        m_next_y = 0.0f;

        for (auto* element : m_elements)
        {
            if (!element->IsShown())
                continue;

            element->SetWndPos(Fvector2(0.0f, m_next_y));
            m_next_y += element->GetWndSize().y + 2.0f;
        }

        SetWndSize(Fvector2(GetWndSize().x, m_next_y));
    }
    const int GetGroupSize() const { return m_elements.size(); };

private:
    xr_vector<CUIWindow*> m_elements;
    float m_next_y = 0.0f;
};


class CUIItemInfoMainGroup
{
public:
    void AddGroup(EItemInfoGroup group, CUIWindow* wnd) { m_groups[group] = wnd; };
    void RemoveGroup(EItemInfoGroup group) { m_groups.erase(group); };
    void ClearGroups() { m_groups.clear(); };

    CUIWindow* GetGroup(EItemInfoGroup group)
        {
            auto it = m_groups.find(group);
            return it != m_groups.end() ? it->second : nullptr;
        }

private:
    xr_map<EItemInfoGroup, CUIWindow*> m_groups;
};

