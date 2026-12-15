#include "Menu.h"
#include "JsonUtils.h"
#include "Easing.h"
#include "Operation/Operation.h"
#include "StageManager/Stage/Stage.h"
#include "GameEngine.h"

constexpr float kFPS = 1.0f / 60.0f;

void Menu::Initialize(std::weak_ptr<Input> input, Stage* stage) {
	input_ = input;
	stage_ = stage;

	state_ = MenuState::Closing;
	isEnd_ = true;

	selectedMenuCategory_ = MenuCategory::Main;
	selectedMenuItem_ = MenuItem::Resume;

	Vector2 position;
	std::unique_ptr<Sprite> sprite;
	std::vector<Vector2> positions;
	std::vector<std::unique_ptr<Sprite>> sprites;

	for (int i = 0; i < 4; ++i) {
		sprite = std::make_unique<Sprite>();
		sprite->Initialize("resources/Menu/Menu_Item.png");
		sprite->SetAnchorPoint({ 0.5f,0.5f });
		sprite->SetSize(Vector2{ 602.0f,85.0f });
		sprite->SetTextureSize({ 602.0f,85.0f });
		sprite->SetTextureLeftTop({ 0.0f,85.0f * i });
		position = { 640.0f,200.0f + 100.0f * i };
		sprite->SetPosition(position);

		positions.push_back(position);
		sprites.push_back(move(sprite));
	}

	menuItemSpritePositions_[Menu::MenuCategory::Main] = positions;
	menuItemSprites_[Menu::MenuCategory::Main] = move(sprites);
	positions.clear();
	sprites.clear();

	sprite = std::make_unique<Sprite>();
	sprite->Initialize("resources/Menu/Menu_Item.png");
	sprite->SetAnchorPoint({ 0.5f,0.5f });
	sprite->SetSize(Vector2{ 602.0f,85.0f });
	sprite->SetTextureSize({ 602.0f,85.0f });
	sprite->SetTextureLeftTop({ 0.0f,85.0f });
	position = { 640.0f,200.0f + 100.0f };
	sprite->SetPosition(position);

	positions.push_back(position);
	sprites.push_back(move(sprite));

	menuItemSpritePositions_[Menu::MenuCategory::Option_Main ] = positions;
	menuItemSprites_[Menu::MenuCategory::Option_Main] = move(sprites);
	positions.clear();
	sprites.clear();

	for (int i = 0; i < 5; ++i) {
		sprite = std::make_unique<Sprite>();
		sprite->Initialize("resources/Menu/Option_Camera_Item.png");
		sprite->SetAnchorPoint({ 0.0f,0.5f });
		sprite->SetSize(Vector2{ 804.0f,80.0f });
		sprite->SetTextureSize({ 804.0f,80.0f });
		sprite->SetTextureLeftTop({ 0.0f,80.0f * i });
		position = { 50.0f,100.0f + 95.0f * i };
		sprite->SetPosition(position);

		positions.push_back(position);
		sprites.push_back(move(sprite));
	}

	menuItemSpritePositions_[Menu::MenuCategory::Option_Camera] = positions;
	menuItemSprites_[Menu::MenuCategory::Option_Camera] = move(sprites);

	OptionCameraTypeSprite_ = std::make_unique<InstancingSprite>();
	OptionCameraTypeSprite_->Initialize("resources/Menu/Option_Camera_CameraType.png");
	for (int i = 0; i < 1; ++i) {
		std::string str = "OptionCameraTypeSprite_" + std::to_string(i);
		OptionCameraTypeSprite_->SetAnchorPoint(str, { 0.0f,0.5f });
		OptionCameraTypeSprite_->SetSize(str, Vector2{ 393.0f,80.0f });
		OptionCameraTypeSprite_->SetTextureSize(str, { 393.0f,80.0f });
	}
	OptionCameraTypeSpriteIndex_ = 0;

	OptionCheckSprite_ = std::make_unique<InstancingSprite>();
	OptionCheckSprite_->Initialize("resources/Menu/Option_Check.png");
	for (int i = 0; i < 1; ++i) {
		std::string str = "OptionCheckSprite_" + std::to_string(i);
		OptionCheckSprite_->SetAnchorPoint(str, { 0.0f,0.5f });
		OptionCheckSprite_->SetSize(str, Vector2{ 69.0f,69.0f });
		OptionCheckSprite_->SetTextureSize(str, { 69.0f,69.0f });
	}

	OptionNumberSprite_ = std::make_unique<InstancingSprite>();
	OptionNumberSprite_->Initialize("resources/Menu/Option_Number.png");
	for (int i = 0; i < 20; ++i) {
		std::string str = "OptionNumberSprite_" + std::to_string(i);
		OptionNumberSprite_->SetAnchorPoint(str, { 0.0f,0.5f });
		OptionNumberSprite_->SetSize(str, Vector2{ 48.0f,74.0f });
		OptionNumberSprite_->SetTextureSize(str, { 48.0f,74.0f });
	}

	backGroundFadeSprite_ = std::make_unique<Sprite>();
	backGroundFadeSprite_->Initialize("resources/DebugResources/white2x2.png");
	backGroundFadeSprite_->SetColor(Vector4{ 0.0f,0.0f,0.0f,0.0f });
	backGroundFadeSprite_->SetSize(Vector2{ 1280.0f,720.0f });
	backGroundFadeSprite_->SetPosition(Vector2{ 0.0f,0.0f });

	contents_ = Option::GetInstance()->GetOptionContents();

	selectSprite_ = 0;

	keyHoldTime_ = 0;
	isStickMagunitude_ = false;
	keyHoldCoolTime_ = 0;
	menuEaseTime_ = 0;
}

void Menu::Update() {
	Pad pad = input_.lock()->GetPad();
	Keyboard keyboard = input_.lock()->GetKeyboard();

	switch (state_)
	{
	case Menu::MenuState::Opening:
		if (menuEaseTime_ < kMaxMenuEaseTime) {
			menuEaseTime_ += kFPS;
			if (menuEaseTime_ >= kMaxMenuEaseTime) {
				menuEaseTime_ = kMaxMenuEaseTime;
				state_ = MenuState::Open;
			}
		}

		backGroundFadeSprite_->SetColor(Vector4{ 0.0f,0.0f,0.0f,Easing::EaseIn(0.0f,0.5f, menuEaseTime_ / kMaxMenuEaseTime) });

		break;
	case Menu::MenuState::Open:

		//キー入力継続時間
		if (pad.Button[PAD_BUTTON_UP].hold || pad.Button[PAD_BUTTON_DOWN].hold || pad.Button[PAD_BUTTON_RIGHT].hold || pad.Button[PAD_BUTTON_LEFT].hold ||
			pad.LeftStick.magnitude > 0.7f ||
			keyboard.keys[DIK_UP].hold || keyboard.keys[DIK_DOWN].hold || keyboard.keys[DIK_RIGHT].hold || keyboard.keys[DIK_LEFT].hold ||
			keyboard.keys[DIK_W].hold || keyboard.keys[DIK_S].hold || keyboard.keys[DIK_D].hold || keyboard.keys[DIK_A].hold
			) {
			++keyHoldTime_;
		} else {
			keyHoldTime_ = 0;
		}

		if (keyHoldCoolTime_ < kMaxKeyHoldCoolTime) {
			++keyHoldCoolTime_;
		}

		switch (selectedMenuCategory_)
		{
		case Menu::MenuCategory::Main:

			if ((pad.Button[PAD_BUTTON_UP].trigger || (pad.Button[PAD_BUTTON_UP].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				((pad.LeftStick.magnitude > 0.7f && pad.LeftStick.vector.y > 0.7f) && (!isStickMagunitude_ || (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				(keyboard.keys[DIK_UP].trigger || (keyboard.keys[DIK_UP].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				(keyboard.keys[DIK_W].trigger || (keyboard.keys[DIK_W].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime)))) {

				int itemIndex = int(selectedMenuItem_) - 1;
				if (itemIndex < int(Menu::MenuItem::Resume)) {
					itemIndex = int(Menu::MenuItem::Exit);
				}
				selectedMenuItem_ = MenuItem(itemIndex);

				keyHoldCoolTime_ = 0;
			}
			if ((pad.Button[PAD_BUTTON_DOWN].trigger || (pad.Button[PAD_BUTTON_DOWN].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				((pad.LeftStick.magnitude > 0.7f && pad.LeftStick.vector.y < -0.7f) && (!isStickMagunitude_ || (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				(keyboard.keys[DIK_DOWN].trigger || (keyboard.keys[DIK_DOWN].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				(keyboard.keys[DIK_S].trigger || (keyboard.keys[DIK_S].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime)))) {

				int itemIndex = int(selectedMenuItem_) + 1;
				if (itemIndex > int(Menu::MenuItem::Exit)) {
					itemIndex = int(Menu::MenuItem::Resume);
				}
				selectedMenuItem_ = MenuItem(itemIndex);

				keyHoldCoolTime_ = 0;
			}

			selectSprite_ = int(selectedMenuItem_) - int(Menu::MenuItem::Resume);

			if (pad.Button[PAD_BUTTON_B].trigger || keyboard.keys[DIK_Z].trigger || keyboard.keys[DIK_X].trigger) {
				switch (selectedMenuItem_)
				{
				case Menu::MenuItem::Resume:
					//メニューを閉じる
					Close();
					break;
				case Menu::MenuItem::Options:
					//オプション画面へ移動
					menuStack_.push(MenuStack{ selectedMenuCategory_, selectedMenuItem_ });
					selectedMenuCategory_ = Menu::MenuCategory::Option_Camera;
					selectedMenuItem_ = Menu::MenuItem::LockOnCameraBaseOffsetY;
					selectSprite_ = int(Menu::MenuItem::LockOnCameraBaseOffsetY) - int(Menu::MenuItem::LockOnCameraBaseOffsetY);
					break;
				case Menu::MenuItem::Title:
					//タイトルへ戻る
					stage_->ChangeScene("Title");

					break;
				case Menu::MenuItem::Exit:
					GameEngine::EndGame();
					break;
				default:
					selectedMenuItem_ = Menu::MenuItem::Resume;
					break;
				}
			}

			break;
		case Menu::MenuCategory::Option_Main:
			switch (selectedMenuItem_)
			{
			case Menu::MenuItem::Option_Camera:
				break;
			default:
				selectedMenuItem_ = Menu::MenuItem::Option_Camera;
				break;
			}
			break;
		case Menu::MenuCategory::Option_Camera:
			if ((pad.Button[PAD_BUTTON_UP].trigger || (pad.Button[PAD_BUTTON_UP].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				((pad.LeftStick.magnitude > 0.7f && pad.LeftStick.vector.y > 0.7f) && (!isStickMagunitude_ || (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				(keyboard.keys[DIK_UP].trigger || (keyboard.keys[DIK_UP].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				(keyboard.keys[DIK_W].trigger || (keyboard.keys[DIK_W].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime)))) {

				int itemIndex = int(selectedMenuItem_) - 1;
				if (itemIndex < int(Menu::MenuItem::LockOnCameraBaseOffsetY)) {
					itemIndex = int(Menu::MenuItem::MainCameraType);
				}
				selectedMenuItem_ = MenuItem(itemIndex);

				keyHoldCoolTime_ = 0;
			}
			if ((pad.Button[PAD_BUTTON_DOWN].trigger || (pad.Button[PAD_BUTTON_DOWN].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				((pad.LeftStick.magnitude > 0.7f && pad.LeftStick.vector.y < -0.7f) && (!isStickMagunitude_ || (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				(keyboard.keys[DIK_DOWN].trigger || (keyboard.keys[DIK_DOWN].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
				(keyboard.keys[DIK_S].trigger || (keyboard.keys[DIK_S].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime)))) {

				int itemIndex = int(selectedMenuItem_) + 1;
				if (itemIndex > int(Menu::MenuItem::MainCameraType)) {
					itemIndex = int(Menu::MenuItem::LockOnCameraBaseOffsetY);
				}
				selectedMenuItem_ = MenuItem(itemIndex);

				keyHoldCoolTime_ = 0;
			}

			selectSprite_ = int(selectedMenuItem_) - int(Menu::MenuItem::LockOnCameraBaseOffsetY);
			switch (selectedMenuItem_)
			{
			case Menu::MenuItem::LockOnCameraBaseOffsetY:
				MenuItemSlider(contents_.lockOnCameraBaseOffsetY, 0.1f, pad, keyboard);
				break;
			case Menu::MenuItem::LockOnCameraBaseOffsetZ:
				MenuItemSlider(contents_.lockOnCameraBaseOffsetZ, 0.1f, pad, keyboard);
				break;
			case Menu::MenuItem::LockOnCameraSideOffset:
				MenuItemSlider(contents_.lockOnCameraSideOffset, 0.1f, pad, keyboard);
				break;
			case Menu::MenuItem::IsChangeCameraButtonHold:
				MenuItemButton(contents_.isChangeCameraButtonHold, pad, keyboard);
				break;
			case Menu::MenuItem::MainCameraType:
				CameraTypeSlider(contents_.mainCameraType, pad, keyboard);
				break;
			default:
				selectedMenuItem_ = Menu::MenuItem::LockOnCameraBaseOffsetY;
				break;
			}
			break;
		default:
			selectedMenuCategory_ = Menu::MenuCategory::Main;
			break;
		}

		isStickMagunitude_ = pad.LeftStick.magnitude > 0.7f;

		//戻る
		if (pad.Button[PAD_BUTTON_START].trigger || pad.Button[PAD_BUTTON_A].trigger || keyboard.keys[DIK_ESCAPE].trigger) {
			ExitCategory();
			Option::GetInstance()->SetOptionContents(contents_);
		}
		break;
	case Menu::MenuState::Closing:
		if (menuEaseTime_ < kMaxMenuEaseTime) {
			menuEaseTime_ += kFPS;
			if (menuEaseTime_ >= kMaxMenuEaseTime) {
				menuEaseTime_ = kMaxMenuEaseTime;
				isEnd_ = true;
			}
		}

		backGroundFadeSprite_->SetColor(Vector4{ 0.0f,0.0f,0.0f,Easing::EaseOut(0.5f,0.0f, menuEaseTime_ / kMaxMenuEaseTime) });
		break;
	default:
		break;
	}
	
	switch (state_)
	{
	case Menu::MenuState::Opening:
		//更新処理
		for (int i = 0; i < menuItemSprites_[selectedMenuCategory_].size(); ++i) {
			if (i == selectSprite_) {
				menuItemSprites_[selectedMenuCategory_][i]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
			} else {
				menuItemSprites_[selectedMenuCategory_][i]->SetColor(Vector4{ 0.5f,0.5f,0.5f,1.0f });
			}
			menuItemSprites_[selectedMenuCategory_][i]->SetPosition(menuItemSpritePositions_[selectedMenuCategory_][i] + Easing::EaseOut(Vector2{ 0.0f,1280 }, {}, menuEaseTime_ / kMaxMenuEaseTime));
		}
		break;
	case Menu::MenuState::Open:
		//更新処理
		for (int i = 0; i < menuItemSprites_[selectedMenuCategory_].size(); ++i) {
			if (i == selectSprite_) {
				menuItemSprites_[selectedMenuCategory_][i]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
			} else {
				menuItemSprites_[selectedMenuCategory_][i]->SetColor(Vector4{ 0.5f,0.5f,0.5f,1.0f });
			}
			menuItemSprites_[selectedMenuCategory_][i]->SetPosition(menuItemSpritePositions_[selectedMenuCategory_][i]);
		}
		break;
	case Menu::MenuState::Closing:
		//更新処理
		for (int i = 0; i < menuItemSprites_[selectedMenuCategory_].size(); ++i) {
			if (i == selectSprite_) {
				menuItemSprites_[selectedMenuCategory_][i]->SetColor(Vector4{ 1.0f,1.0f,1.0f,1.0f });
			} else {
				menuItemSprites_[selectedMenuCategory_][i]->SetColor(Vector4{ 0.5f,0.5f,0.5f,1.0f });
			}
			menuItemSprites_[selectedMenuCategory_][i]->SetPosition(menuItemSpritePositions_[selectedMenuCategory_][i] + Easing::EaseIn({}, Vector2{ 0.0f,1280 }, menuEaseTime_ / kMaxMenuEaseTime));
		}
		break;
	default:
		break;
	}

	//更新処理
	for (const auto& sprite : menuItemSprites_[selectedMenuCategory_]) {
		sprite->Update();
	}

	for (int i = 0; i < 1; ++i) {
		std::string str = "OptionCameraTypeSprite_" + std::to_string(i);
		OptionCameraTypeSprite_->SetSize(str, Vector2{ 0.0f,0.0f });
	}
	for (int i = 0; i < 1; ++i) {
		std::string str = "OptionCheckSprite_" + std::to_string(i);
		OptionCheckSprite_->SetSize(str, Vector2{ 0.0f,0.0f });
	}
	for (int i = 0; i < 20; ++i) {
		std::string str = "OptionNumberSprite_" + std::to_string(i);
		OptionNumberSprite_->SetSize(str, Vector2{ 0.0f,0.0f });
	}

	switch (selectedMenuCategory_)
	{
		break;
	case Menu::MenuCategory::Option_Camera:
		for (int i = 0; i < menuItemSpritePositions_[selectedMenuCategory_].size(); ++i) {
			switch (Menu::MenuItem(i + int(Menu::MenuItem::LockOnCameraBaseOffsetY)))
			{
			case Menu::MenuItem::LockOnCameraBaseOffsetY:
				DrawOptionNumber(contents_.lockOnCameraBaseOffsetY, menuItemSpritePositions_[selectedMenuCategory_][i] + Vector2{ 804.0f,0.0f });
				break;
			case Menu::MenuItem::LockOnCameraBaseOffsetZ:
				DrawOptionNumber(contents_.lockOnCameraBaseOffsetZ, menuItemSpritePositions_[selectedMenuCategory_][i] + Vector2{ 804.0f,0.0f });
				break;
			case Menu::MenuItem::LockOnCameraSideOffset:
				DrawOptionNumber(contents_.lockOnCameraSideOffset, menuItemSpritePositions_[selectedMenuCategory_][i] + Vector2{ 804.0f,0.0f });
				break;
			case Menu::MenuItem::IsChangeCameraButtonHold:
				DrawOptionCheck(contents_.isChangeCameraButtonHold, menuItemSpritePositions_[selectedMenuCategory_][i] + Vector2{ 804.0f,0.0f });
				break;
			case Menu::MenuItem::MainCameraType:
				DrawOptionCameraType(contents_.mainCameraType, menuItemSpritePositions_[selectedMenuCategory_][i] + Vector2{ 804.0f,0.0f });
				break;
			default:
				break;
			}
		}
		break;
	default:
		break;
	}

	backGroundFadeSprite_->Update();
	OptionNumberSprite_->Update();
	OptionCheckSprite_->Update();
	OptionCameraTypeSprite_->Update();
}

void Menu::Draw() {

	backGroundFadeSprite_->Draw2D();

	for (const auto& sprite : menuItemSprites_[selectedMenuCategory_]) {
		sprite->Draw2D();
	}

	OptionNumberSprite_->Draw2D();
	OptionCheckSprite_->Draw2D();
	OptionCameraTypeSprite_->Draw2D();

	OptionNumberSpriteIndex_ = 0;
	OptionCameraTypeSpriteIndex_ = 0;
	OptionCheckSpriteIndex_ = 0;
}


void Menu::ExitCategory() {
	if (menuStack_.empty()) {
		Close();
		return;
	}
	MenuStack stack = menuStack_.top();
	selectedMenuCategory_ = stack.category;
	selectedMenuItem_ = stack.item;
	menuStack_.pop();
}

void Menu::Open() {
	menuEaseTime_ = 0.0f;
	state_ = MenuState::Opening;
	selectedMenuCategory_ = Menu::MenuCategory::Main;
	selectedMenuItem_ = Menu::MenuItem::Resume;
	isEnd_ = false;
}

void Menu::Close() {
	menuEaseTime_ = 0.0f;
	state_ = MenuState::Closing;
	//空白で上書き
	menuStack_ = std::stack<MenuStack>();
}

template <typename T>
void Menu::MenuItemSlider(T& optionItem, T value, Pad pad, Keyboard keyboard) {

	if ((pad.Button[PAD_BUTTON_RIGHT].trigger || (pad.Button[PAD_BUTTON_RIGHT].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		((pad.LeftStick.magnitude > 0.7f && pad.LeftStick.vector.x > 0.7f) && (!isStickMagunitude_ || (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		(keyboard.keys[DIK_RIGHT].trigger || (keyboard.keys[DIK_RIGHT].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		(keyboard.keys[DIK_D].trigger || (keyboard.keys[DIK_D].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime)))) {

		optionItem += value;

		keyHoldCoolTime_ = 0;
	} else if ((pad.Button[PAD_BUTTON_LEFT].trigger || (pad.Button[PAD_BUTTON_LEFT].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		((pad.LeftStick.magnitude > 0.7f && pad.LeftStick.vector.x < -0.7f) && (!isStickMagunitude_ || (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		(keyboard.keys[DIK_LEFT].trigger || (keyboard.keys[DIK_LEFT].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		(keyboard.keys[DIK_A].trigger || (keyboard.keys[DIK_A].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime)))) {

		optionItem -= value;

		keyHoldCoolTime_ = 0;
	}

	if (optionItem < 0) {
		optionItem = 0;
	}
}

void Menu::MenuItemButton(int& optionItem, Pad pad, Keyboard keyboard)  const {
	if (pad.Button[PAD_BUTTON_B].trigger ||
		keyboard.keys[DIK_X].trigger ||
		keyboard.keys[DIK_SPACE].trigger) {

		optionItem = 1 - optionItem;
	}
}

//カメラを選択する設定項目
void Menu::CameraTypeSlider(GameCamera::CameraType& optionItem, Pad pad, Keyboard keyboard) {

	if ((pad.Button[PAD_BUTTON_RIGHT].trigger || (pad.Button[PAD_BUTTON_RIGHT].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		((pad.LeftStick.magnitude > 0.7f && pad.LeftStick.vector.x > 0.7f) && (!isStickMagunitude_ || (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		(keyboard.keys[DIK_RIGHT].trigger || (keyboard.keys[DIK_RIGHT].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		(keyboard.keys[DIK_D].trigger || (keyboard.keys[DIK_D].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime)))) {

		optionItem = GameCamera::CameraType(int(optionItem) + 1);

		if (int(optionItem) > GameCamera::CameraType::WideViewCamera) {
			optionItem = GameCamera::CameraType::LockOnCamera;
		}
		keyHoldCoolTime_ = 0;
	} else if ((pad.Button[PAD_BUTTON_LEFT].trigger || (pad.Button[PAD_BUTTON_LEFT].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		((pad.LeftStick.magnitude > 0.7f && pad.LeftStick.vector.x < -0.7f) && (!isStickMagunitude_ || (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		(keyboard.keys[DIK_LEFT].trigger || (keyboard.keys[DIK_LEFT].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime))) ||
		(keyboard.keys[DIK_A].trigger || (keyboard.keys[DIK_A].hold && (keyHoldTime_ >= kMaxKeyHodlTime && keyHoldCoolTime_ >= kMaxKeyHoldCoolTime)))) {

		optionItem = GameCamera::CameraType(int(optionItem) - 1);

		if (int(optionItem) < GameCamera::CameraType::LockOnCamera) {
			optionItem = GameCamera::CameraType::WideViewCamera;
		}
		keyHoldCoolTime_ = 0;
	}
}

void Menu::DrawOptionNumber(float optionItem, Vector2 position) {

	std::string str;
	int number = int(optionItem);
	for (int i = 0; i < 3; i++) {
		if (number <= 0 && i != 0) {
			number /= 10;
			continue;
		}
		str = "OptionNumberSprite_" + std::to_string(OptionNumberSpriteIndex_);
		OptionNumberSprite_->SetSize(str, Vector2{ 48.0f,74.0f });
		OptionNumberSprite_->SetAnchorPoint(str, { 0.0f,0.5f });
		OptionNumberSprite_->SetTextureSize(str, { 48.0f,74.0f });
		OptionNumberSprite_->SetTextureLeftTop(str, { 48.0f * (number % 10),0.0f });
		OptionNumberSprite_->SetPosition(str, position + Vector2{48.0f * (2 - i),0.0f});

		++OptionNumberSpriteIndex_;

		number /= 10;
	}

	str = "OptionNumberSprite_" + std::to_string(OptionNumberSpriteIndex_);
	OptionNumberSprite_->SetSize(str, Vector2{ 8.0f,74.0f });
	OptionNumberSprite_->SetAnchorPoint(str, { 0.0f,0.5f });
	OptionNumberSprite_->SetTextureSize(str, { 8.0f,74.0f });
	OptionNumberSprite_->SetTextureLeftTop(str, { 480.0f,0.0f });
	OptionNumberSprite_->SetPosition(str, position + Vector2{ 48.0f * 3,0.0f });

	++OptionNumberSpriteIndex_;

	str = "OptionNumberSprite_" + std::to_string(OptionNumberSpriteIndex_);
	OptionNumberSprite_->SetSize(str, Vector2{ 48.0f,74.0f });
	OptionNumberSprite_->SetAnchorPoint(str, { 0.0f,0.5f });
	OptionNumberSprite_->SetTextureSize(str, { 48.0f,74.0f });
	OptionNumberSprite_->SetTextureLeftTop(str, { 48.0f * (int(optionItem * 10) % 10),0.0f });
	OptionNumberSprite_->SetPosition(str, position + Vector2{ 48.0f * 3 + 8,0.0f });

	++OptionNumberSpriteIndex_;
}

void Menu::DrawOptionCheck(int optionItem, Vector2 position) {
	std::string str;
	str = "OptionCheckSprite_" + std::to_string(OptionCheckSpriteIndex_);
	OptionCheckSprite_->SetSize(str, Vector2{ 69.0f,69.0f });
	OptionCheckSprite_->SetAnchorPoint(str, { 0.0f,0.5f });
	OptionCheckSprite_->SetTextureLeftTop(str, { 69.0f,69.0f * optionItem });
	OptionCheckSprite_->SetPosition(str, position);

	++OptionCheckSpriteIndex_;
}

void Menu::DrawOptionCameraType(GameCamera::CameraType optionItem, Vector2 position) {
	std::string str;
	str = "OptionCameraTypeSprite_" + std::to_string(OptionCameraTypeSpriteIndex_);
	OptionCameraTypeSprite_->SetSize(str, Vector2{ 393.0f,80.0f });
	OptionCameraTypeSprite_->SetAnchorPoint(str, { 0.0f,0.5f });
	OptionCameraTypeSprite_->SetTextureLeftTop(str, { 393.0f,80.0f * int(optionItem) });
	OptionCameraTypeSprite_->SetPosition(str, position);

	++OptionCameraTypeSpriteIndex_;
}