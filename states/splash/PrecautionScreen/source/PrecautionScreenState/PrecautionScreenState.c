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

#include <I18n.h>
#include <Languages.h>
#include <MessageDispatcher.h>
#include <Singleton.h>
#include <Sound.h>
#include <Telegram.h>

#include "PrecautionScreenState.h"

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' DECLARATIONS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

extern StageROMSpec PrecautionScreenStage;

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' DATA
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

enum SplashScreenMessageTypes
{
	kMessageAllowUserInput = kMessagePluginsFirst + 1
};

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' PUBLIC METHODS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void PrecautionScreenState::enter(ListenerObject owner)
{
	Base::enter(this, owner);

	// Play start-up sound
	extern SoundSpec PrecautionScreenIntroSoundSpec;
	Sound::playSound(&PrecautionScreenIntroSoundSpec, NULL, kSoundPlaybackNormal, NULL);

	// Show this screen for at least 2 seconds
	// As defined by Nintendo in the official development manual (Appendix 1)
	Keypad::disable();
	PrecautionScreenState::sendMessageTo(this, owner, kMessageAllowUserInput, 2000, 0);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

bool PrecautionScreenState::processMessage(ListenerObject owner __attribute__ ((unused)), Telegram telegram)
{
	switch(Telegram::getMessage(telegram))
	{
		case kMessageAllowUserInput:
		{
			Keypad::enable();
			break;
		}
	}

	return false;
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void PrecautionScreenState::print()
{
	const char* strBody = I18n::getText(I18n::getInstance(), kStringPrecautionScreenBody);
	FontSize textSize = Printer::getTextSize
	(
		
		strBody,
		__PLUGIN_PRECAUTION_SCREEN_TEXT_FONT
	);

	Printer::text
	(
		
		strBody,
		(__HALF_SCREEN_WIDTH_IN_TILES) - (textSize.x >> 1),
		(__HALF_SCREEN_HEIGHT_IN_TILES) - (textSize.y >> 1),
		__PLUGIN_PRECAUTION_SCREEN_TEXT_FONT
	);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' PRIVATE METHODS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void PrecautionScreenState::constructor()
{
	// Always explicitly call the base's constructor 
	Base::constructor();

	this->stageSpec = (StageSpec*)&PrecautionScreenStage;
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void PrecautionScreenState::destructor()
{
	// Always explicitly call the base's destructor 
	Base::destructor();
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
