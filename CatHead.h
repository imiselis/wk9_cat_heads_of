#pragma once
#include "ofMain.h"

class CatHead {
public:
	CatHead(const std::vector<ofColor> & furColors);

	void update();
	void keepInCanvas();
	void display();

	ofColor fur; // fur color
	glm::vec2 pos; // current position
	glm::vec2 vel; // movement per frame
	std::vector<glm::vec2> trail; // array of past positions
	float size; // head diameter
	int trailLength; // how many past positions to keep

private:
	void drawFace(ofColor c);
	void circleOutlined(float x, float y, float diameter, ofColor c);
	void triangleOutlined(float x1, float y1, float x2, float y2, float x3, float y3, ofColor c);
};
