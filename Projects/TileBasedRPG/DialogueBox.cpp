#include "DialogueBox.h"

// when made/opened (animate)
// when leaving close (animate)

void DialogueBox::update_text() {
	if ((text_draw_container.getGlobalBounds().size).y > ((text_draw_end - text_draw_start).y)) {
		line_if_overflow = text_to_print.find("\n", line_if_overflow) + 1;
	}
	std::string string_to_draw = text_to_print.substr(line_if_overflow, current_char - line_if_overflow);
	text_draw_container.setString(string_to_draw);
	text_draw_container.setPosition(text_draw_start);
	text_draw_container.setFillColor(sf::Color::White);

}

void DialogueBox::update() {
	update_text();
	if (finish) return;
	if (cooldown != 0) cooldown++;
	if (cooldown > FRAME_RATE * .8f) cooldown = 0;
	
	current_char += TEXT_SPEED;
	int msgL = text_to_print.length();

	if (dont_hold_player && current_char >= msgL) {
		finish = true;
		return;
	}
	if (!event_container.global_events.has_value()) return;
	if (const auto* isPressed = event_container.getValue().getIf<sf::Event::KeyPressed>()) {
		if (isPressed->code == sf::Keyboard::Key::Enter)
			int msgL = text_to_print.length();
		
		if (current_char >= msgL) 
				finish = true;
		
		if (cooldown == 0) {
			current_char = msgL;
			cooldown++;
		}
	}
}


void DialogueBox::set_position(sf::Vector2f pos) {
	this->background.setPosition(pos);
}
void DialogueBox::set_size(sf::Vector2f size) {
	this->background.setSize(size);
}
void DialogueBox::show() {
	this->background.showUI();
}
void DialogueBox::hide() {
	this->background.hideUI();
}
bool DialogueBox::isFinished() {
	return finish;
}

void DialogueBox::keep_text_wrapped(std::string& string_to_wrap) {
	std::string parsed_string = "";
	std::string word = "";
	
	for(char& letter : string_to_wrap){
		word += letter;
		if (letter == ' ' || &string_to_wrap[string_to_wrap.length() - 1] == &letter) {
			text_draw_container.setString(parsed_string + word);
			if (text_draw_container.getGlobalBounds().size.x > (text_draw_end - text_draw_start).x) {
				parsed_string += '\n';
			}
			parsed_string += word;
			word = "";

		}
	}
	string_to_wrap = parsed_string;
	text_draw_container.setString("");

}
void DialogueBox::add_to_current_conversation(std::string to_add) {
	finish = false;		
	keep_text_wrapped(to_add);
	text_to_print += " \n" + to_add;
}
void DialogueBox::load_conversation(bool dont_hold_player,std::string dialogue) {
	this->background.setPosition({ WINDOW_WIDTH * .25f,0 });
	this->background.setSize({ WINDOW_WIDTH * .5f,WINDOW_HEIGHT * 0.22f });
	text_draw_container.setFont(*global_resource_manager.getFont(FONT_NAMES::TALKING));
	
	maintainTextScale(text_draw_container, 16);

	if (!portrait.has_value()) 
		text_draw_start = background.getPosition() + margin;

	text_draw_end = background.getPosition() + background.getSize() - margin;

	text_draw_container.setString("");
	finish = false;
	this->dont_hold_player = dont_hold_player;
	this->current_char = 0;
	line_if_overflow = 0;


	keep_text_wrapped(dialogue);
	this->text_to_print = dialogue;
	this->show();
}


void DialogueBox::draw(sf::RenderWindow& window) {
	if (background.hide) return;
		this->background.draw(window);
		window.draw(text_draw_container);

}
