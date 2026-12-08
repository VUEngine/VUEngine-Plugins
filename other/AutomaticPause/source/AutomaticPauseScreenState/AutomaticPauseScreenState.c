/*
 * VUEngine Plugins Library
 *
 * © Jorge Eremiev <jorgech3@gmail.com> and Christian Radke <c.radke@posteo.de>
 *
 * For the full copyright and license information, please view the LICENSE file
 * that was distributed with this source code.
 */

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// INCLUDES
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

#include <string.h>

#include <BodyManager.h>
#include <Camera.h>
#include <CameraEffectManager.h>
#include <I18n.h>
#include <Languages.h>
#include <MessageDispatcher.h>
#include <Printer.h>
#include <Singleton.h>
#include <VUEngine.h>

#include "AutomaticPauseScreenState.h"

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' DECLARATIONS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

extern StageROMSpec AutomaticPauseScreenStage;

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' PUBLIC METHODS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

bool AutomaticPauseScreenState::onEvent(ListenerObject eventFirer, uint16 eventCode)
{
	switch(eventCode)
	{
		case kEventEffectFadeInComplete:
		{
			// Re-enable user input
			Keypad::enable();

			return false;
		}

		case kEventEffectFadeOutComplete:
		{
			// Re-enable user input
			Keypad::enable();

			// Resume game
			VUEngine::unpause(GameState::safeCast(this));

			return false;
		}
	}

	return Base::onEvent(this, eventFirer, eventCode);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AutomaticPauseScreenState::enter(ListenerObject owner __attribute__ ((unused)))
{
	Base::enter(this, owner);

	// Load stage
	GameState::configureStage(this, (StageSpec*)&AutomaticPauseScreenStage, NULL);

	// Print text
	const char* strTitle = I18n::getText(I18n::getInstance(), kStringAutomaticPauseTitle);
	const char* strBody = I18n::getText(I18n::getInstance(), kStringAutomaticPauseBody);

	FontSize strAutomaticPauseSize = Printer::getTextSize
	(
		strTitle,
		__PLUGIN_AUTOMATIC_PAUSE_TITLE_TEXT_FONT
	);

	FontSize strAutomaticPauseTextSize = Printer::getTextSize
	(
		strBody,
		__PLUGIN_AUTOMATIC_PAUSE_BODY_TEXT_FONT
	);

	uint8 strHeaderXPos = ((__HALF_SCREEN_WIDTH_IN_TILES) - (strAutomaticPauseSize.x >> 1));
	
	Printer::text
	(
		strTitle,
		strHeaderXPos,
		18,
		__PLUGIN_AUTOMATIC_PAUSE_TITLE_TEXT_FONT
	);

	uint8 strTextXPos = (__HALF_SCREEN_WIDTH_IN_TILES) - (strAutomaticPauseTextSize.x >> 1);
	
	Printer::text
	(
		strBody,
		strTextXPos,
		19 + strAutomaticPauseSize.y,
		__PLUGIN_AUTOMATIC_PAUSE_BODY_TEXT_FONT
	);

	// Disable user input
	Keypad::disable();

	// Start clocks to start animations
	GameState::startClocks(this);

	// Fade in screen
	AutomaticPauseScreenState::fadeIn(this, __FADE_DELAY);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AutomaticPauseScreenState::exit(ListenerObject owner __attribute__ ((unused)))
{
	Base::exit(this, owner);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AutomaticPauseScreenState::processUserInput(const UserInput*  userInput)
{
	if(K_STA & userInput->pressedKey)
	{
		// Disable user input
		Keypad::disable();

		// Fade out screen
		AutomaticPauseScreenState::fadeOut(this, __FADE_DELAY);
	}
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' PRIVATE METHODS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AutomaticPauseScreenState::constructor()
{
	// Always explicitly call the base's constructor 
	Base::constructor();
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AutomaticPauseScreenState::destructor()
{
	// Always explicitly call the base's destructor 
	Base::destructor();
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
