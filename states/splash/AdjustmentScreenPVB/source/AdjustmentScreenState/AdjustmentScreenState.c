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
#include <LowPowerManager.h>
#include <Singleton.h>
#include <VUEngine.h>

#include "AdjustmentScreenState.h"

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' PUBLIC METHODS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AdjustmentScreenState::enter(ListenerObject owner)
{
	Base::enter(this, owner);

	this->stream = false;
	this->transform = false;
	this->updatePhysics = false;
	this->processCollisions = false;

	AdjustmentScreenState::init(this);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AdjustmentScreenState::exit(ListenerObject owner)
{
	// Reset low power indicator position
	AdjustmentScreenState::resetLowPowerIndicatorPosition(this);

	Base::exit(this, owner);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AdjustmentScreenState::suspend(ListenerObject owner)
{
	Base::suspend(this, owner);

	// Set low power indicator position
	AdjustmentScreenState::resetLowPowerIndicatorPosition(this);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AdjustmentScreenState::resume(ListenerObject owner)
{
	Base::resume(this, owner);

	AdjustmentScreenState::init(this);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AdjustmentScreenState::processUserInput(const UserInput*  userInput)
{
	if(userInput->pressedKey & (K_STA | K_SEL | K_A | K_B))
	{
		if(VUEngine::isPaused())
		{
			Camera::startEffect(Camera::getInstance(), kFadeOut, __FADE_DELAY);
			VUEngine::unpause(GameState::safeCast(this));
		}
		else
		{
			SplashScreenState::loadNextState(this);
		}
	}
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' PRIVATE METHODS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AdjustmentScreenState::constructor()
{
	// Always explicitly call the base's constructor 
	Base::constructor();

	extern StageROMSpec AdjustmentScreenStage;

	this->stageSpec = (StageSpec*)&AdjustmentScreenStage;
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AdjustmentScreenState::destructor()
{
	// Always explicitly call the base's destructor 
	Base::destructor();
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AdjustmentScreenState::init()
{
	// Set low power indicator position
	AdjustmentScreenState::setLowPowerIndicatorPosition(this);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AdjustmentScreenState::setLowPowerIndicatorPosition()
{
	LowPowerManager::setPosition
	(
		LowPowerManager::getInstance(), __PLUGIN_ADJUSTMENT_SCREEN_PVB_LOW_POWER_INDICATOR_X_POSITION, 
		__PLUGIN_ADJUSTMENT_SCREEN_PVB_LOW_POWER_INDICATOR_Y_POSITION
	);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AdjustmentScreenState::resetLowPowerIndicatorPosition()
{
	LowPowerManager::setPosition
	(
		LowPowerManager::getInstance(), __PLUGIN_LOW_POWER_INDICATOR_X_POSITION, __PLUGIN_LOW_POWER_INDICATOR_Y_POSITION
	);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
