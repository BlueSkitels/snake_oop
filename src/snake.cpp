#include "snake.h"
#include "screen.h"

CSnake::CSnake(CRect r, char _c /*=' '*/):
  CFramedWindow(r, _c)
{
	direction = Direction::RIGHT;
	CPoint start_pos = CPoint(5,2);
	for(int i = 0; i < 3; i++){
		Segment segment = {
			CPoint(start_pos.x - i, start_pos.y),
			CPoint(start_pos.x - i, start_pos.y)
		};
		this->body.segments.push_back(segment);
	}
}

int CSnake::getBodySize(){
	return body.segments.size();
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
}

void CSnake::update(){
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
}

bool CSnake::handleEvent(int key){
	switch(key){
		case 'W':
		case 'w':
			if(this->direction != Direction::DOWN){
				this->direction = Direction::UP;
			}
			return true;
		case 'A':
		case 'a':
			if(this->direction != Direction::RIGHT){
				this->direction = Direction::LEFT;
			}
			return true;
		case 'S':
		case 's':
			if(this->direction != Direction::UP){
				this->direction = Direction::DOWN;
			}
			return true;
		case 'd':
		case 'D':
			if(this->direction != Direction::LEFT){
				this->direction = Direction::RIGHT;
			}
			return true;
	}
	return false;
}