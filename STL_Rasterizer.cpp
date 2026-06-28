/*
STL_Rasterizer.cpp

STL-Rasterizer - A STL Rasterizer and Renderer written in C++.
Copyright (C) 2026  Noah Forkenbrock <asr-forkenbrock> 

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "STL_Rasterizer.h"

sf::RenderWindow window(sf::VideoMode(1280, 720), "STL Rasterizer");


void STL_Viewer::LoadGrpahicsTools(){
    if(!font.loadFromFile("FONT.ttf")){
        std::cerr << "Error loading font! \n";
    }
}


void STL_Viewer::rotateX(float &y, float &z, float angle){
  float rad = angle * PI / 180;
  float cosA = cos(rad);
  float sinA = sin(rad); 
  float newY = y * cosA - z * sinA;
  float newZ = y * sinA + z * cosA;
  y = newY; z = newZ; 
}


void STL_Viewer::rotateY(float &x, float &z, float angle){
  float rad = angle * PI / 180;
  float cosA = cos(rad);
  float sinA = sin(rad); 
  float newX = x * cosA + z * sinA;
  float newZ = -x * sinA + z * cosA;
  x = newX; z = newZ;
}


void STL_Viewer::rotateZ(float &x, float &y, float angle){
  float rad = angle * PI / 180;
  float cosA = cos(rad);
  float sinA = sin(rad);
  float newX = x * cosA - y * sinA;
  float newY = x * sinA + y * cosA;
  x = newX; y = newY;
}


void STL_Viewer::LoadFile(std::string filename){
    file_name = filename; 
    std::cout << "Loading STL file...\n";
    std::cout << "File: " << filename << "\n";
    std::ifstream file(filename);
    if(!file.is_open()){ std::cout << "Failed to open file! \n"; return; }
    std::string line, token;
    while(std::getline(file, line)){
        std::stringstream ss(line);
        ss >> token;
        if(token == "facet"){
            facet f;
            ss >> token >> f.normal.x >> f.normal.y >> f.normal.z;
            std::getline(file, line); 
            for(int i=0; i<3; ++i){
                std::getline(file, line); std::stringstream vss(line);
                vss >> token >> f.vertexs[i].x >> f.vertexs[i].y >> f.vertexs[i].z;
            }
            original_facets.push_back(f);
            std::getline(file, line); std::getline(file, line); 
        }
    }
    file.close();
    std::cout << "Triangles: " << original_facets.size() << "\n"; 

    indices = new int[original_facets.size()]; 
    depths = new float[original_facets.size()];     
    rotate_facets = original_facets; 
    std::cout << "Rendering STL...\n";
}


int STL_Viewer::partition(float* depths, int* indices, int low, int high){
    float pivot = depths[high];
    int i = (low - 1);
    for(int j=low; j<high; j++){
        if(depths[j] >= pivot){
            i++; 
            float tempDepth = depths[i];
            depths[i] = depths[j];
            depths[j] = tempDepth; 
            int tempIdx = indices[i];
            indices[i] = indices[j];
            indices[j] = tempIdx;
        }
    } 
    float tempDepth = depths[i + 1];
    depths[i + 1] = depths[high];
    depths[high] = tempDepth; 
    int tempIdx = indices[i + 1];
    indices[i + 1] = indices[high];
    indices[high] = tempIdx;
    return (i + 1);
}


void STL_Viewer::quickSort(float* depths, int* indices, int low, int high){
    if(low < high){
        int pi = partition(depths, indices, low, high); 
        quickSort(depths, indices, low, pi - 1);
        quickSort(depths, indices, pi + 1, high);
    }
}


void STL_Viewer::Triangle(int x1, int y1, int x2, int y2, int x3, int y3, sf::Color mesh_color, sf::Color fill_color){
    sf::ConvexShape triangle; 
    triangle.setPointCount(3); 
    triangle.setPoint(0, sf::Vector2f(x1, y1)); 
    triangle.setPoint(1, sf::Vector2f(x2, y2)); 
    triangle.setPoint(2, sf::Vector2f(x3, y3)); 
    triangle.setFillColor(mesh_color); 
    window.draw(triangle);

    triangle.setPoint(0, sf::Vector2f(x1, y1-1)); 
    triangle.setPoint(1, sf::Vector2f(x2, y2-1)); 
    triangle.setPoint(2, sf::Vector2f(x3, y3-1)); 
    triangle.setFillColor(fill_color); 
    window.draw(triangle);
}


void STL_Viewer::arrangeFaces(int centerX, int centerY, float angleX, float angleY, float angleZ){
    for(size_t i = 0; i < rotate_facets.size(); i++){
        for(int j = 0; j < 3; j++){
            rotateX(rotate_facets[i].vertexs[j].y, rotate_facets[i].vertexs[j].z, angleX);
            rotateY(rotate_facets[i].vertexs[j].x, rotate_facets[i].vertexs[j].z, angleY);
            rotateZ(rotate_facets[i].vertexs[j].x, rotate_facets[i].vertexs[j].y, angleZ);
        }
    }

    x_angle += angleX; while(x_angle >= 360){ x_angle-=360; } while(x_angle <= -360){ x_angle+=360; }
    y_angle += angleY; while(y_angle >= 360){ y_angle-=360; } while(y_angle <= -360){ y_angle+=360; }
    z_angle += angleZ; while(z_angle >= 360){ z_angle-=360; } while(z_angle <= -360){ z_angle+=360; }

    for(size_t i=0; i < rotate_facets.size(); i++){
        indices[i] = i; depths[i] = (rotate_facets[i].vertexs[0].z + rotate_facets[i].vertexs[1].z + rotate_facets[i].vertexs[2].z) / 3.0f;
    }

    quickSort(depths, indices, 0, (int)rotate_facets.size() - 1);
}


void STL_Viewer::RenderFile(int centerX, int centerY, float angleX, float angleY, float angleZ){
    window.clear(); 
    arrangeFaces(centerX, centerY, angleX, angleY, angleZ); 
    for(long unsigned int t=0; t<rotate_facets.size(); t++){
        int i = indices[t]; 
        float zDepth2 = rotate_facets[i].vertexs[2].z + 250; 
        float zDepth1 = rotate_facets[i].vertexs[1].z + 250; 
        float zDepth0 = rotate_facets[i].vertexs[0].z + 250; 

        Triangle(
            centerX + (rotate_facets[i].vertexs[2].x / zDepth2) * SCALE_3D * 10, centerY + (rotate_facets[i].vertexs[2].y / zDepth2) * SCALE_3D * 10, 
            centerX + (rotate_facets[i].vertexs[1].x / zDepth1) * SCALE_3D * 10, centerY + (rotate_facets[i].vertexs[1].y / zDepth1) * SCALE_3D * 10, 
            centerX + (rotate_facets[i].vertexs[0].x / zDepth0) * SCALE_3D * 10, centerY + (rotate_facets[i].vertexs[0].y / zDepth0) * SCALE_3D * 10, 
            sf::Color(54, 60, 64, 255), 
            sf::Color(53, 157, 222, 255)
        );
    }
}


void STL_Viewer::FPS_Meter(){
    static int fps_current=0; 
    static int fps_count=0; 

    if(m_Clock.getElapsedTime().asSeconds() >= 1.0f){
        fps_current = fps_count; 
        fps_count=0; 
        m_Clock.restart(); 
    } fps_count++; 

    if(fps_current > 1000){ fps_current=999; }

    sf::Text text; text.setFont(font); text.setString("FPS: " + std::to_string(fps_current)); 
    text.setCharacterSize(16); text.setFillColor(sf::Color::White); 
    text.setPosition(1210, 10); window.draw(text);
}


void STL_Viewer::DisplayRender(){
    while(window.isOpen()){
        RenderFile(centerX, centerY, moveX, moveY, moveZ); 
        moveX=0; moveY=0; moveZ=0; 
 
        sf::Text text; text.setFont(font); text.setString("File: " + file_name); 
        text.setCharacterSize(16); text.setFillColor(sf::Color::White); 
        text.setPosition(10, 10); window.draw(text);

        text.setFont(font); text.setString("X: " + std::to_string(int(x_angle))); 
        text.setCharacterSize(16); text.setFillColor(sf::Color::White); 
        text.setPosition(10, 50); window.draw(text);

        text.setFont(font); text.setString("Y: " + std::to_string(int(y_angle))); 
        text.setCharacterSize(16); text.setFillColor(sf::Color::White); 
        text.setPosition(10, 70); window.draw(text);

        text.setFont(font); text.setString("Z: " + std::to_string(int(z_angle))); 
        text.setCharacterSize(16); text.setFillColor(sf::Color::White); 
        text.setPosition(10, 90); window.draw(text);

        FPS_Meter(); 

        window.display();
        sf::Event event;
        while(window.pollEvent(event)){
            if(event.type == sf::Event::Closed){ window.close(); return; }     
            if(event.type == sf::Event::MouseWheelScrolled){ SCALE_3D += event.mouseWheelScroll.delta; }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Left)){ moveY = -1; }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Right)){ moveY = 1; }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Up)){ moveX = 1; }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Down)){ moveX = -1; }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::A)){ moveZ = -1; }
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::D)){ moveZ = 1; }
            
            mousePosWindow = sf::Mouse::getPosition(window);
            mouse_x = mousePosWindow.x; 
            mouse_y = mousePosWindow.y; 
        }
        if(moveY == 0){ moveY = mouse_x - mouse_prev_x; }
        if(moveZ == 0){ moveZ = mouse_y - mouse_prev_y; }
        mouse_prev_x = mouse_x; 
        mouse_prev_y = mouse_y; 
    }
}
