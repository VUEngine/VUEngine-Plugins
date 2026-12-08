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

#include <Camera.h>
#include <CameraEffectManager.h>
#include <VUEngine.h>

#include "SplashScreenState.h"

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' PUBLIC METHODS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void SplashScreenState::constructor()
{
	// Always explicitly call the base's constructor 
	Base::constructor();

	// Init class members
	this->stageSpec = NULL;
	this->nextState = NULL;
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void SplashScreenState::destructor()
{
	// Always explicitly call the base's destructor 
	Base::destructor();
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

bool SplashScreenState::onEvent(ListenerObject eventFirer, uint16 eventCode)
{
	switch(eventCode)
	{
		case kEventEffectFadeInComplete:
		{
			// Enable user input
			Keypad::enable();

			return false;
		}

		case kEventEffectFadeOutComplete:
		{
			// Switch to next stage
			VUEngine::changeState(this->nextState);

			return false;
		}
	}

	return Base::onEvent(this, eventFirer, eventCode);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void SplashScreenState::enter(ListenerObject owner)
{
	Base::enter(this, owner);

	if(NULL != this->stageSpec)
	{
		SplashScreenState::configureStage(this, this->stageSpec, NULL);
	}

	SplashScreenState::print(this);

	// Start clocks to start animations
	SplashScreenState::startClocks(this);

	Keypad::disable();

	// Start fade in effect
	SplashScreenState::fadeIn(this, __FADE_DELAY);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void SplashScreenState::exit(ListenerObject owner)
{
	Base::exit(this, owner);

	// Destroy the state
	delete this;
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void SplashScreenState::suspend(ListenerObject owner)
{
	// Do a fade out effect
	SplashScreenState::fadeOut(this, __FADE_DELAY);

	Base::suspend(this, owner);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void SplashScreenState::resume(ListenerObject owner)
{
	Base::resume(this, owner);
	SplashScreenState::print(this);
	Keypad::disable();
	SplashScreenState::fadeIn(this, __FADE_DELAY);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void SplashScreenState::processUserInput(const UserInput* userInput)
{
	if(userInput->pressedKey & (K_STA | K_SEL | K_A | K_B))
	{
		SplashScreenState::loadNextState(this);
	}
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

bool SplashScreenState::processMessage(ListenerObject owner __attribute__ ((unused)), Telegram telegram __attribute__ ((unused)))
{
	return false;
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void SplashScreenState::setNextState(GameState nextState)
{
	this->nextState = nextState;
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void SplashScreenState::loadNextState()
{
	// Disable user input
	Keypad::disable();

	SplashScreenState::fadeOut(this, __FADE_DELAY);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void SplashScreenState::print()
{}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
