#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {
	ofBackground(ofColor::fromHex(0x685f54));
	ofSetFrameRate(60);

	furColors = {
		ofColor(237, 201, 175), // white
		ofColor(205, 127, 50), // orange
		ofColor(111, 78, 55), // brown
		ofColor(72, 60, 50) // black
	};

	// build the cats loop
	for (int i = 0; i < numCats; i++) {
		cats.push_back(CatHead(furColors));
	}
}

//--------------------------------------------------------------
void ofApp::update() {
	// move every cat and keep it inside the window loop
	for (size_t i = 0; i < cats.size(); i++) {
		cats[i].update();
		cats[i].keepInCanvas();
	}
}

//--------------------------------------------------------------
void ofApp::draw() {

	// draw cat loop
	for (size_t i = 0; i < cats.size(); i++) {
		cats[i].display();
	}
}
