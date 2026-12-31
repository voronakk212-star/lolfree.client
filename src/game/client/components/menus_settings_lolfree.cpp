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
		DoLine_ColorPicker(&s_AccentColorResetId, 25.0f, 13.0f, 5.0f, &LeftView, "LOLFREE", &g_Config.m_ClLolfreeAccentColor, ColorRGBA(1.0f, 0.41f, 0.71f, 1.0f), false);

		RightView.HSplitTop(25.0f, &Button, &RightView);
		Ui()->DoScrollbarOption(&g_Config.m_ClLolfreeOverlayAlpha, &g_Config.m_ClLolfreeOverlayAlpha, &Button, Localize("Opacity"), 0, 100, &CUi::ms_LinearScrollbarScale, 0u, "%");

		RightView.HSplitTop(5.0f, nullptr, &RightView);
		RightView.HSplitTop(25.0f, &Button, &RightView);
		Ui()->DoScrollbarOption(&g_Config.m_ClUiScale, &g_Config.m_ClUiScale, &Button, "UI Scale", 50, 200, &CUi::ms_LinearScrollbarScale, 0u, "%");
	}
	else if(s_CurTab == LOLFREE_TAB_GAMEPLAY)
	{
		MainView.VSplitMid(&LeftView, &RightView, 20.0f);

		static CButtonContainer s_FpsColorResetId;
		DoLine_ColorPicker(&s_FpsColorResetId, 25.0f, 13.0f, 5.0f, &LeftView, "FPS Color", &g_Config.m_ClLolfreeAccentColor, ColorRGBA(1.0f, 0.41f, 0.71f, 1.0f), false);

		RightView.HSplitTop(25.0f, &Button, &RightView);
		Ui()->DoScrollbarOption(&g_Config.m_ClLolfreeFpsAlpha, &g_Config.m_ClLolfreeFpsAlpha, &Button, Localize("Opacity"), 0, 100, &CUi::ms_LinearScrollbarScale, 0u, "%");
	}
	else if(s_CurTab == LOLFREE_TAB_MISC)
	{
		MainView.HSplitTop(25.0f, &Button, &MainView);
		Ui()->DoScrollbarOption(&g_Config.m_ClLolfreeBindConfirmMs, &g_Config.m_ClLolfreeBindConfirmMs, &Button, "Bind notice", 500, 5000, &CUi::ms_LinearScrollbarScale, 0u, " ms");
	}
	else if(s_CurTab == LOLFREE_TAB_CONFIGS)
	{
		static CButtonContainer s_aThemeButtons[4];
		const char *apLabels[] = {"Dark", "Pink", "Purple", "White"};
		const unsigned aUiColors[] = {0xFF000000, 0xFF201018, 0xFF181020, 0xFF303030};
		const unsigned aAccents[] = {0xFF69B4, 0xFF69B4, 0x9B59B6, 0xFFFFFF};
		const int aOverlayAlphas[] = {45, 35, 35, 25};

		for(int i = 0; i < 4; ++i)
		{
			MainView.HSplitTop(25.0f, &Button, &MainView);
			if(DoButton_Menu(&s_aThemeButtons[i], apLabels[i], 0, &Button))
			{
				g_Config.m_UiColor = aUiColors[i];
				g_Config.m_ClLolfreeAccentColor = aAccents[i];
				g_Config.m_ClLolfreeOverlayAlpha = aOverlayAlphas[i];
			}
			MainView.HSplitTop(5.0f, nullptr, &MainView);
		}

		MainView.HSplitTop(10.0f, nullptr, &MainView);
		static CButtonContainer s_ResetButton;
		MainView.HSplitTop(25.0f, &Button, &MainView);
		if(DoButton_Menu(&s_ResetButton, Localize("Reset"), 0, &Button))
		{
			g_Config.m_UiColor = 0xFF000000;
			g_Config.m_ClLolfreeAccentColor = 0xFF69B4;
			g_Config.m_ClLolfreeOverlayAlpha = 45;
			g_Config.m_ClUiScale = 100;
			g_Config.m_ClLolfreeFpsAlpha = 100;
			g_Config.m_ClLolfreeBindConfirmMs = 2000;
		}
	}
}
