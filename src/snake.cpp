#include "snake.h"
#include "screen.h"
#include <cstring>

//TODO: create template function Clamp() for minimum interval


CSnake::CSnake(CRect r, char _c /*=' '*/):
	CFramedWindow(r, _c),
	modal_window(CRect(CPoint(r.topleft.x + (r.size.x - 30)/2, r.topleft.y + (r.size.y - 14)/2),CPoint(30,14)), _c),
	movement_timer(150),
	rng(std::random_device{}())
{
	food.symbol = 'O';
	direction = Direction::RIGHT;
	next_direction = direction;
	paused = true;
	lost = false;
	score = 0;
	best_score = 0;
	CPoint start_pos = CPoint(5,2);
	for(int i = 0; i < 3; i++){
		Segment segment = {
			CPoint(start_pos.x - i, start_pos.y),
			CPoint(start_pos.x - i, start_pos.y)
		};
		this->body.segments.push_back(segment);
	}
	spawnFood();
}
CModalWindow::CModalWindow(CRect r, char _c) : 
CFramedWindow(r, _c){
	visible = true;
	variant = ModalVariant::PAUSED;
    title = "PAUSED";
    geom.topleft = CFramedWindow::geom.topleft;
	this->size = CPoint(r.size);
}

int CSnake::getBodySize(){
	return body.segments.size();
}
bool CSnake::isFieldOccupied(CPoint pos){
	for(const Segment &segment : body.segments){
		if(segment.position.x == pos.x && segment.position.y == pos.y){
			return true;
		}
	}
	return false;
}
void CSnake::spawnFood(){
	std::uniform_int_distribution<int> dist_x(1, geom.size.x - 2);
	std::uniform_int_distribution<int> dist_y(1, geom.size.y - 2);

	CPoint pos;
	do{
		pos.x = dist_x(rng);
		pos.y = dist_y(rng);
	}while(isFieldOccupied(pos));

	food.position = pos;
}
void CSnake::eat(){
	CPoint last_pos = body.segments[getBodySize() - 1].prev_position;
	Segment new_segment = {last_pos, last_pos};
	body.segments.push_back(new_segment);
}

void CSnake::paint(){
	CFramedWindow::paint();

	int body_size = getBodySize();
	for(int i = 0; i < body_size; i++){
		int x = geom.topleft.x + this->body.segments[i].position.x;
		int y = geom.topleft.y + this->body.segments[i].position.y;
		gotoyx(y,x);
		if(i == 0){
			printl("*");
		}else{
			printl("+");
		}
	}
	gotoyx(geom.topleft.y + food.position.y, geom.topleft.x + food.position.x);
	printl("%c",food.symbol);
	gotoyx(geom.topleft.y - 1, geom.topleft.x);
	printl("|SCORE: %3u|     |BEST: %3u|   |SPEED: %u|", score, best_score, movement_timer.getInterval());
	modal_window.paint();
	CPoint modal_size = modal_window.getSize();
	modal_window.winGotoxy(geom.topleft.x + (geom.size.x - modal_size.x)/2, geom.topleft.y + (geom.size.y - modal_size.y)/2);
}

void CSnake::reset(){
	body.segments.clear();
	direction = Direction::RIGHT;
	next_direction = direction;
	score = 0;
	lost = false;
	modal_window.setVariant(ModalVariant::PAUSED);
	CPoint start_pos = CPoint(5,2);
	for(int i = 0; i < 3; i++){
		Segment segment = {
			CPoint(start_pos.x - i, start_pos.y),
			CPoint(start_pos.x - i, start_pos.y)
		};
		this->body.segments.push_back(segment);
	}
	movement_timer.setInterval(150);
	spawnFood();
}
void CSnake::update(){
	if(paused || !movement_timer.isReady()){
		return;
	}
	if(this->isMoveLegal()){
		direction = next_direction;
	}
	this->body.segments[0].prev_position = body.segments[0].position;
	CPoint move;
	switch(this->direction){
		case Direction::RIGHT:
			move = {1,0};
		break;
		case Direction::LEFT:
			move = {-1,0};
		break;
		case Direction::UP:
			move = {0,-1};
		break;
		case Direction::DOWN:
			move = {0,1};
		break;
	}
	CPoint& head = body.segments[0].position;
	head += move;
	if(checkCollision()){
		modal_window.setVariant(ModalVariant::LOST);
		modal_window.toggleVisibility();
		if(score > best_score){
			best_score = score;
		}
		modal_window.setScores(score, best_score);
		paused = true;
		lost = true;
	}

	if(head.x < 1){
		head.x = geom.size.x - 2;
	}
	else if(head.x > geom.size.x - 2){
		head.x = 1;
	}

	if(head.y < 1){
		head.y = geom.size.y - 2;
	}
	else if(head.y > geom.size.y - 2){
		head.y = 1;
	}
	for(int i = 1; i < getBodySize(); i++){
		this->body.segments[i].prev_position = this->body.segments[i].position;
		this->body.segments[i].position = this->body.segments[i - 1].prev_position;
	}
	if(head == food.position){
		score++;
		unsigned int interval = movement_timer.getInterval();
		unsigned int new_interval = interval * 0.98f;
		movement_timer.setInterval(new_interval);
		eat();
		spawnFood();
	}
}

bool CSnake::handleEvent(int key){
	if(paused){
		CFramedWindow::handleEvent(key);
	}
	switch(key){
		case 'W':
		case 'w':
			if(next_direction != Direction::DOWN && !paused){
				next_direction = Direction::UP;
			}
			return true;
		case 'A':
		case 'a':
			if(next_direction != Direction::RIGHT && !paused){
				next_direction = Direction::LEFT;
			}
			return true;
		case 'S':
		case 's':
			if(next_direction != Direction::UP && !paused){
				next_direction = Direction::DOWN;
			}
			return true;
		case 'd':
		case 'D':
			if(next_direction != Direction::LEFT && !paused){
				next_direction = Direction::RIGHT;
			}
			return true;
		case 'P':
		case 'p':
			if(!lost){
				paused = !paused;
				modal_window.toggleVisibility();
			}
			return true;
		case 'R':
		case 'r':
			if(paused){
				reset();
			}
			return true;
	}
	return false;
}
bool CSnake::checkCollision(){
	CPoint head = body.segments[0].position;
	for(int i = 1; i < getBodySize(); i++){
		if(head == body.segments[i].position){
			return true;
		}
	}
	return false;
}
bool CSnake::isMoveLegal(){
	switch(next_direction){
		case Direction::LEFT:
			if(direction == Direction::RIGHT){
				return false;
			}
			break;
		case Direction::RIGHT:
			if(direction == Direction::LEFT){
				return false;
			}
			break;
		case Direction::UP:
			if(direction == Direction::DOWN){
				return false;
			}
			break;
		case Direction::DOWN:
			if(direction == Direction::UP){
				return false;
			}
			break;
	}	
	return true;
}
unsigned int CSnake::getScore(){
	return score;
}
unsigned int CSnake::getBestScore(){
	return best_score;
}
void CModalWindow::paint(){
    if(!visible){
        return;
    }
	for(int y = geom.topleft.y; y < geom.topleft.y + geom.size.y; y++){
		if((y == geom.topleft.y) || (y == geom.topleft.y + geom.size.y-1)){
			for(int x = geom.topleft.x; x < geom.topleft.x + geom.size.x; x++){
				gotoyx(y, x);
				if((x == geom.topleft.x) || (x == geom.topleft.x + geom.size.x-1))
					printl ("+");
				else
					printl ("-");
			}
		}
		else{
			for(int x = geom.topleft.x; x < geom.topleft.x + geom.size.x; x++){
				gotoyx(y, x);
				if((x == geom.topleft.x) || (x == geom.topleft.x + geom.size.x-1))
					printl ("|");
				else
					printl ("%c", c);
			}
		}
	}
    int x = geom.topleft.x + (int)(geom.size.x - strlen(title.c_str()))/2;
    int y = geom.topleft.y;
	gotoyx(y,x);
	printl("%s", title.c_str()); 
	if(variant == ModalVariant::PAUSED){
		std::vector<const char *>texts = {
			"WASD - move",
			"Arrow keys - move window",
			"             when paused",
			"P/p - Toggle pause",
			"R/r - Restart the game",
			"Q/q - Quit"
		};
		x = geom.topleft.x + 2;
		y = geom.topleft.y + 3;
		for(size_t i = 0; i < texts.size(); i++){
			gotoyx(y+i,x);
			printl("%s",texts[i]);
		}
	}else{
		std::string score_str = "Score: " + std::to_string(score);
		std::string best_score_str = "Best score: " + std::to_string(best_score);
		x = geom.topleft.x + (geom.size.x - score_str.length())/2;
		y = geom.topleft.y + (geom.size.y - score_str.length())/2 + 1;
		gotoyx(y,x);
		printl("%s", score_str.c_str());
		y+=2;
		x = geom.topleft.x + (geom.size.x - best_score_str.length())/2;
		gotoyx(y,x);
		printl("%s", best_score_str.c_str());
		const char *restart_str = "Press R to restart";
		y+=3;
		x = geom.topleft.x + (geom.size.x - strlen(restart_str))/2;
		gotoyx(y,x);
		printl("%s", restart_str);
	}
}
void CModalWindow::winGotoxy(int x, int y){
	geom.topleft.x = x;
	geom.topleft.y = y;
}
void CModalWindow::toggleVisibility(){
	visible = !visible;
}
void CModalWindow::setVariant(ModalVariant variant){
	this->variant = variant;
	if(variant == ModalVariant::LOST){
		title = "GAME OVER";
	}else{
		title = "PAUSED";
	}
}
void CModalWindow::setScores(unsigned int score, unsigned int best_score){
	this->score = score;
	this->best_score = best_score;
}
CPoint CModalWindow::getSize(){
	return size;
}