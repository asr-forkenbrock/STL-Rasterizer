/*
STL_Rasterizer.h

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

#ifndef RASTERIZER_H
#define RASTERIZER_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <string>
#include <sstream>

extern sf::RenderWindow window;

class STL_Viewer{
    public: 
        ~STL_Viewer(){
            delete[] indices; indices = nullptr; 
            delete[] depths; depths = nullptr; 
        }

        void rotateX(float &y, float &z, float angle); 
        void rotateY(float &x, float &z, float angle); 
        void rotateZ(float &x, float &y, float angle); 
        void LoadFile(std::string filename); 
        int partition(float* depths, int* indices, int low, int high); 
        void quickSort(float* depths, int* indices, int low, int high); 
        void arrangeFaces(int centerX, int centerY, float angleX, float angleY, float angleZ); 
        void RenderFile(int centerX, int centerY, float angleX, float angleY, float angleZ); 
        void FPS_Meter(); 
        void DisplayRender(); 
        void Triangle(int x1, int y1, int x2, int y2, int x3, int y3, sf::Color mesh_color, sf::Color fill_color); 
        void LoadGrpahicsTools(); 

    private: 
        sf::Vector2i mousePosWindow = sf::Mouse::getPosition(window); 
        sf::Font font; 
        sf::Clock m_Clock; 

        struct vertex{
            float x;
            float y;
            float z;
        }; 

        struct facet{
            vertex normal; 
            vertex vertexs[3]; 
        }; 

        std::vector<facet> original_facets; 
        std::vector<facet> rotate_facets; 
        std::string file_name; 
        int* indices; 
        float* depths; 
        int centerX = 640;
        int centerY = 360;
        float PI = 3.1459; 
        float SCALE_3D = 50;
        float x_angle=0; 
        float y_angle=0; 
        float z_angle=0; 
        int moveX=0;
        int moveY=0; 
        int moveZ=0; 
        int mouse_x; 
        int mouse_y; 
        int mouse_prev_x; 
        int mouse_prev_y; 
}; 

#endif