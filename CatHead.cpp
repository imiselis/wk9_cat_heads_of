#include "CatHead.h"

// constructor: runs once per cat and sets its random starting values
CatHead::CatHead(const std::vector<ofColor> & furColors) {
	fur = furColors[(int)ofRandom(furColors.size())];
	pos = glm::vec2(ofRandomWidth(), ofRandomHeight());
	vel = glm::vec2(ofRandom(-5, 5), ofRandom(-5, 5));
	size = ofRandom(50, 90);
	trailLength = (int)ofRandom(2, 6) * 6;
}

void CatHead::update() {
	trail.push_back(pos); // remember where the head was
	while ((int)trail.size() > trailLength) {
		trail.erase(trail.begin()); // drop the oldest position
	}
	pos += vel;
}

void CatHead::keepInCanvas() {
	if (pos.x > ofGetWidth() || pos.x < 0) vel.x = -vel.x;
	if (pos.y > ofGetHeight() || pos.y < 0) vel.y = -vel.y;
}

void CatHead::display() {
	ofColor c = fur;

	// ghost trail: older ghosts are smaller and more transparent
	ofFill();
	for (size_t i = 0; i < trail.size(); i++) {
		float alpha = ofMap(i, 0, trail.size(), 0, 150);
		float ghostSize = ofMap(i, 0, trail.size(), size * 0.4, size);
		ofSetColor(c, (int)alpha);
		ofDrawCircle(trail[i].x, trail[i].y, ghostSize / 2);
	}

	drawFace(c);
}

void CatHead::drawFace(ofColor c) {
	float s = size;

	ofPushMatrix();
	ofTranslate(pos.x, pos.y);
	ofSetLineWidth(2);

	// ears: loop runs twice, side is -1 (left) then 1 (right)
	for (int side = -1; side <= 1; side += 2) {
		ofPushMatrix();
		ofTranslate(side * s * 0.2, -s * 0.3);
		triangleOutlined(-s * 0.2, 0, s * 0.2, 0, side * s * 0.04, -s * 0.45, c);
		ofPopMatrix();
	}

	// head
	circleOutlined(0, 0, s, c);

	// eyes: loop runs twice, white eye with a dark pupil in the center
	for (int side = -1; side <= 1; side += 2) {
		circleOutlined(side * s * 0.2, -s * 0.05, s * 0.22, ofColor(255));
		ofSetColor(20);
		ofDrawCircle(side * s * 0.2, -s * 0.05, s * 0.05);
	}

	// nose
	ofSetLineWidth(1);
	triangleOutlined(-s * 0.05, s * 0.08, s * 0.05, s * 0.08, 0, s * 0.14, ofColor(255, 130, 150));

	// whiskers: 3 on each side
	ofSetColor(0);
	ofSetLineWidth(1.3);
	for (int i = 0; i < 3; i++) {
		float wy = s * 0.12 + i * s * 0.05;
		float tilt = (i - 1) * s * 0.06;
		ofDrawLine(-s * 0.15, wy, -s * 0.55, wy + tilt);
		ofDrawLine(s * 0.15, wy, s * 0.55, wy + tilt);
	}

	ofPopMatrix();
}

// openFrameworks shapes have no outline, so draw the fill and then an outline
void CatHead::circleOutlined(float x, float y, float diameter, ofColor c) {
	ofFill();
	ofSetColor(c);
	ofDrawCircle(x, y, diameter / 2);
	ofNoFill();
	ofSetColor(0);
	ofDrawCircle(x, y, diameter / 2);
	ofFill();
}

void CatHead::triangleOutlined(float x1, float y1, float x2, float y2, float x3, float y3, ofColor c) {
	ofFill();
	ofSetColor(c);
	ofDrawTriangle(x1, y1, x2, y2, x3, y3);
	ofNoFill();
	ofSetColor(0);
	ofDrawTriangle(x1, y1, x2, y2, x3, y3);
	ofFill();
}
