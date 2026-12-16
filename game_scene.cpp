#include "game_scene.h"

static Ref<Texture> load_tex(const String &path) {
	Ref<Image> img;
	img.instance();
	img->load_from_file(path);

	Ref<Texture> tex;
	tex.instance();
	tex->create_from_image(img);
	return tex;
}

static Ref<Image> make_flipped_x(const Ref<Image> &src) {
	Ref<Image> copy = src->duplicate();
	int w = copy->get_width();
	int h = copy->get_height();

	copy->lock();
	for (int y = 0; y < h; ++y) {
		for (int x = 0; x < w / 2; ++x) {
			Color left_c  = copy->get_pixel(x, y);
			Color right_c = copy->get_pixel(w - 1 - x, y);
			copy->set_pixel(x, y, right_c);
			copy->set_pixel(w - 1 - x, y, left_c);
		}
	}
	copy->unlock();
	return copy;
}

GameScene::GameScene() {
	Renderer::initialize();
	//GUI::initialize();

	frame_buffer.instance();
	frame_buffer->create(800, 600);

	for (int i = 0; i < 3; ++i) {
		down_tex[i] = load_tex("./assets/sprites/player/player_down_" + String::num_int64(i) + ".png");
		up_tex[i]   = load_tex("./assets/sprites/player/player_up_"   + String::num_int64(i) + ".png");

		Ref<Image> side_img;
		side_img.instance();
		side_img->load_from_file("./assets/sprites/player/player_side_" + String::num_int64(i) + ".png");

		side_tex[i].instance();
		side_tex[i]->create_from_image(side_img);

		Ref<Image> flipped_img = make_flipped_x(side_img);
		side_right_tex[i].instance();
		side_right_tex[i]->create_from_image(flipped_img);
	}

	player.instance();
	player->Init(Vector2(0, 0), Vector2(50, 50), 300);
}

GameScene::~GameScene() {
	//GUI::destroy();
	Renderer::destroy();
}

void GameScene::draw_player(Renderer *r) {
	int frame = player->anim_frame;
	Ref<Texture> tex;

	switch (player->facing) {
		case Facing::Up:
			tex = up_tex[frame];
			break;
		case Facing::Down:
			tex = down_tex[frame];
			break;
		case Facing::Left:
			tex = side_tex[frame];
			break;
		case Facing::Right:
			tex = side_right_tex[frame];
			break;
	}

	r->draw_texture(tex, Rect2(player->position.x, player->position.y, player->size.x, player->size.y));
}

void GameScene::input_event(const Ref<InputEvent> &event) {
	Ref<InputEventKey> key = event;

	if (key.is_valid()) {
		if (key->is_echo()) {
			return;
		}

		bool pressed = key->is_pressed();

		switch (key->get_scancode()) {
			case KEY_UP:    up    = pressed; break;
			case KEY_DOWN:  down  = pressed; break;
			case KEY_LEFT:  left  = pressed; break;
			case KEY_RIGHT: right = pressed; break;
			default: break;
		}
	}
}

void GameScene::update(float delta) {
	Vector2 moveDirection {
		(float)right - (float)left,
		(float)down  - (float)up
	};

	player->SetMoveDirection(moveDirection);
	player->Update(delta);
}

void GameScene::render() {
	Renderer *r = Renderer::get_singleton();

	r->clear_screen(Color(0.08f, 0.08f, 0.08f));
	r->camera_2d_projection_set_to_window();

	float winW = AppWindow::get_singleton()->get_width();
	float winH = AppWindow::get_singleton()->get_height();

	Vector2 screen_center(winW / 2.0f, winH / 2.0f);
	Vector2 player_center = player->position + (player->size * 0.5f);

	Transform2D camera;
	camera.translate(screen_center - player_center);

	r->camera_2d_push_model_view_matrix(camera);

	r->draw_line_rect(Rect2(100, 100, 40, 40));
	r->draw_line_rect(Rect2(150, 100, 40, 40), Color(1, 1, 0));
	r->draw_line_rect(Rect2(200, 100, 40, 40), Color(1, 1, 1), 4);

	draw_player(r);

	r->camera_2d_pop_model_view_matrix();
}
