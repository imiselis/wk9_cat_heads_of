#pragma once
#include "CatHead.h"
#include "ofMain.h"

class ofApp : public ofBaseApp {
public:
	void setup();
	void update();
	void draw();

	int numCats = 50;
	std::vector<ofColor> furColors; // array of fur colors
	std::vector<CatHead> cats; // array of cats
};
