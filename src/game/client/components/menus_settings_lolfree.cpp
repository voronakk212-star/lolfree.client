/* (c) Magnus Auvinen. See licence.txt in the root of the distribution for more information. */
/* If you are missing that file, acquire a complete release at teeworlds.com.                */
#include "menus.h"

#include <base/color.h>

#include <engine/graphics.h>
#include <engine/shared/config.h>

#include <game/client/gameclient.h>
#include <game/client/ui.h>
#include <game/localization.h>

enum
{
	LOLFREE_TAB_VISUALS = 0,
	LOLFREE_TAB_GAMEPLAY,
	LOLFREE_TAB_MISC,
	LOLFREE_TAB_CONFIGS,
	NUMBER_OF_LOLFREE_TABS = 4,
};

void CMenus::RenderSettingsLolfree(CUIRect MainView)
{
	static int s_CurTab = 0;
	CUIRect TabBar, Button, LeftView, RightView;

	MainView.HSplitTop(25.0f, &TabBar, &MainView);
	const float TabWidth = TabBar.w / (float)NUMBER_OF_LOLFREE_TABS;
	static CButtonContainer s_aPageTabs[NUMBER_OF_LOLFREE_TABS] = {};
	const char *apTabNames[NUMBER_OF_LOLFREE_TABS] = {"VISUALS", "GAMEPLAY", "MISC", "CONFIGS"};

	for(int Tab = 0; Tab < NUMBER_OF_LOLFREE_TABS; ++Tab)
	{
		TabBar.VSplitLeft(TabWidth, &Button, &TabBar);
		const int Corners = Tab == 0 ? IGraphics::CORNER_L : (Tab == NUMBER_OF_LOLFREE_TABS - 1 ? IGraphics::CORNER_R : IGraphics::CORNER_NONE);
		if(DoButton_MenuTab(&s_aPageTabs[Tab], apTabNames[Tab], s_CurTab == Tab, &Button, Corners, nullptr, nullptr, nullptr, nullptr, 4.0f))
		{
			s_CurTab = Tab;
		}
	}

	MainView.HSplitTop(10.0f, nullptr, &MainView);

	if(s_CurTab == LOLFREE_TAB_VISUALS)
	{
		MainView.VSplitMid(&LeftView, &RightView, 20.0f);

		static CButtonContainer s_UiColorResetId;
		DoLine_ColorPicker(&s_UiColorResetId, 25.0f, 13.0f, 5.0f, &LeftView, Localize("UI Color"), &g_Config.m_UiColor, ColorRGBA(0.0f, 0.0f, 0.0f, 1.0f), false, nullptr, true);

		static CButtonContainer s_AccentColorResetId;
		DoLine_ColorPicker(&s_AccentColorResetId, 25.0f, 13.0f, 5.0f, &LeftView, "LOLFREE", &g_Config.m_ClLolfreeAccentColor, ColorRGBA(1.0f, 1.0f, 1.0f, 1.0f), false);

		RightView.HSplitTop(25.0f, &Button, &RightView);
		Ui()->DoScrollbarOption(&g_Config.m_ClLolfreeOverlayAlpha, &g_Config.m_ClLolfreeOverlayAlpha, &Button, Localize("Opacity"), 0, 100, &CUi::ms_LinearScrollbarScale, 0u, "%");
	}
	else if(s_CurTab == LOLFREE_TAB_GAMEPLAY)
	{
		MainView.VSplitMid(&LeftView, &RightView, 20.0f);

		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhud, Localize("Show ingame HUD"), &g_Config.m_ClShowhud, &LeftView, 20.0f);
		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudHealthAmmo, Localize("Show health, shields and ammo"), &g_Config.m_ClShowhudHealthAmmo, &LeftView, 20.0f);
		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudScore, Localize("Show score"), &g_Config.m_ClShowhudScore, &LeftView, 20.0f);
		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowfps, Localize("Show FPS"), &g_Config.m_ClShowfps, &LeftView, 20.0f);

		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudDDRace, Localize("Show DDRace HUD"), &g_Config.m_ClShowhudDDRace, &RightView, 20.0f);
		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowhudJumpsIndicator, Localize("Show jumps indicator"), &g_Config.m_ClShowhudJumpsIndicator, &RightView, 20.0f);
		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_ClShowLocalTimeAlways, Localize("Show local time always"), &g_Config.m_ClShowLocalTimeAlways, &RightView, 20.0f);
	}
	else if(s_CurTab == LOLFREE_TAB_MISC)
	{
		static CButtonContainer s_aMiscButtons[3];
		const char *apLabels[] = {Localize("Controls"), Localize("Language"), Localize("Credits")};
		const int aPages[] = {SETTINGS_CONTROLS, SETTINGS_LANGUAGE, SETTINGS_CREDITS};

		for(int i = 0; i < 3; ++i)
		{
			MainView.HSplitTop(25.0f, &Button, &MainView);
			if(DoButton_Menu(&s_aMiscButtons[i], apLabels[i], 0, &Button))
			{
				g_Config.m_UiSettingsPage = aPages[i];
			}
			MainView.HSplitTop(5.0f, nullptr, &MainView);
		}
	}
	else if(s_CurTab == LOLFREE_TAB_CONFIGS)
	{
		static CButtonContainer s_aConfigButtons[3];
		const char *apLabels[] = {Localize("Appearance"), Localize("Graphics"), Localize("DDNet")};
		const int aPages[] = {SETTINGS_APPEARANCE, SETTINGS_GRAPHICS, SETTINGS_DDNET};

		for(int i = 0; i < 3; ++i)
		{
			MainView.HSplitTop(25.0f, &Button, &MainView);
			if(DoButton_Menu(&s_aConfigButtons[i], apLabels[i], 0, &Button))
			{
				g_Config.m_UiSettingsPage = aPages[i];
			}
			MainView.HSplitTop(5.0f, nullptr, &MainView);
		}

		MainView.HSplitTop(10.0f, nullptr, &MainView);
		static CButtonContainer s_ResetButton;
		MainView.HSplitTop(25.0f, &Button, &MainView);
		if(DoButton_Menu(&s_ResetButton, Localize("Reset"), 0, &Button))
		{
			g_Config.m_UiColor = 0xFF000000;
			g_Config.m_ClLolfreeAccentColor = 0xFFFFFF;
			g_Config.m_ClLolfreeOverlayAlpha = 45;
		}
	}
}
