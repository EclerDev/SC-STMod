#pragma once
#include "stdafx.h"
#include "ui/UIWindow.h"
#include "ui/UIStatic.h"
#include "inventory_item.h"
#include "SC_UI.h"
#include "SSCArtefactInfo.h"

// Маленький фрейм, который высвечивается при наведении на предмет. Оба классса бы потом вынести отсюда, потому что они нужны будут везде

enum class eSmallBoxInfoTypes : u8
{
    eInfoNone,
    // название и персональность
    eInfoName,
    // используется ли в крафтах
    eInfoCrafting,
    // способ получения
    eInfoHowGet,
    //цена предмета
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



    eInfoMax
};


enum class eSmallInfoBoxPrice : u8
{
    ePrice
};

enum class eSmallInfoBoxArtRare : u8
{
    eRarity
};

enum class eSmallInfoBoxArtCommon : u8
{
    eArtNewest,
    eArtCond,
    eArtMaxCond
};

enum class eSmallInfoBoxSubclass : u8
{
    eSubclass
};

//Не уверен что стоит так делать, но пока что для работоспособности остановимся на таком варианте
//using CUIItemSmallInfoPrice = CUIItemInfoGroup<eSmallInfoBoxPrice>;
//using CUIItemSmallInfoArtRare = CUIItemInfoGroup<eSmallInfoBoxArtRare>;
//using CUIItemSmallInfoArtCommon = CUIItemInfoGroup<eSmallInfoBoxArtCommon>;
//using CUIItemSmallInfoSubclass = CUIItemInfoGroup<eSmallInfoBoxSubclass>;



class CUIItemSmallInfoGroup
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




class CUIItemSmallInfoBox : public CUIWindow
{
private:
    typedef CUIWindow inherited;
public:
    CUIItemSmallInfoBox();
    virtual ~CUIItemSmallInfoBox();

    virtual void Init();
    //virtual void Update() override;
    //virtual void Draw() override;
    void SetCommonInfo(CInventoryItem* item);
    void SetCommonInfo(SArtefactInfo* info);
    void ClearCommonInfo();

    void SetAfInfo(CInventoryItem* item);
    void SetAfInfo(SArtefactInfo* info);
    void ClearAfInfo();

    void SetContainerInfo(CInventoryItem* item);
    void ClearContainerInfo();

    void SetWeaponInfo();
    void ClearWeaponInfo() {};

    void SetOutfitInfo() {};
    void ClearOutfitInfo() {};

    void SetBarterItemInfo() {};
    void ClearBarterItemInfo() {};

    void SetEatableItemInfo() {};
    void ClearEatableItemInfo() {};

    void SetAttachItemInfo() {};
    void ClearAttachItemInfo() {};

    void ShowByItem(CInventoryItem* item);
    void ShowByInfo(SArtefactInfo* info);

    virtual void Show();
    virtual void Hide();
    virtual void AdjustHeight();
    void SetPosition();

protected:
    CUIStatic UI_back;
    CUIStatic UI_rankSquare;
    CUIStatic UI_gray_square;

    CUIScrollView* m_stats_scroll = nullptr;

    CUIItemInfoMainGroup UI_main_group;

    float m_size_y = 0.f;


    CInventoryItem* m_item = nullptr;
};
