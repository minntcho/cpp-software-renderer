#include "renderer/exercises.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <iterator>
using namespace renderer;
#define CHECK(x) do { if (!(x)) { std::cerr << "Failed: " << #x << " at line " << __LINE__ << '\n'; return 1; } } while(false)
bool near(double a,double b) { return std::abs(a-b)<1e-8; }
int main(int argc,char** argv) {
    if (argc!=2) return 2;
    int n=std::atoi(argv[1]);
    Image im(64,64);
    switch(n) {
    case 1: {
        CHECK(im.set(7,3,white)); CHECK(im.set(12,37,white)); CHECK(im.set(62,53,white));
        CHECK(!im.set(-1,0,red)); CHECK(!im.set(64,0,red));
        CHECK(im.get(7,3)==white); CHECK(im.get(0,0)==black);
        CHECK(im.set(0,0,red)); CHECK(im.write_tga("test.tga"));
        std::ifstream in("test.tga",std::ios::binary);
        std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(in)),{});
        CHECK(bytes.size()==18+64*64*3); CHECK(bytes[2]==2 && bytes[12]==64 && bytes[14]==64 && bytes[16]==24 && bytes[17]==32);
        CHECK(bytes[18]==0 && bytes[19]==0 && bytes[20]==255);
        break;
    }
    case 2: {
        for (Point end : {Point{20,10},Point{10,20},Point{2,10},Point{10,2},Point{20,20},Point{2,2},Point{2,20},Point{20,2}}) {
            Image a(32,32), b(32,32);
            line(a,{10,10},end,white); line(b,end,{10,10},white);
            CHECK(a.get(10,10)==white && a.get(end.x,end.y)==white);
            int count=0, reversed=0;
            for(int y=0;y<32;++y) for(int x=0;x<32;++x) { if(a.get(x,y)==white) ++count; if(b.get(x,y)==white) ++reversed; }
            CHECK(count==std::max(std::abs(end.x-10),std::abs(end.y-10))+1);
            CHECK(reversed==count);
        }
        line(im,{-2,3},{2,3},red); CHECK(im.get(0,3)==red);
        line(im,{4,4},{4,4},white); CHECK(im.get(4,4)==white);
        break;
    }
    case 3: {
        triangle(im,{2,2},{10,2},{2,10},white);
        CHECK(im.get(2,2)==white && im.get(4,4)==white && im.get(6,6)==white);
        CHECK(im.get(9,9)==black);
        Image reversed(64,64);
        triangle(reversed,{2,10},{10,2},{2,2},white);
        for(int y=0;y<64;++y) for(int x=0;x<64;++x) CHECK(im.get(x,y)==reversed.get(x,y));
        triangle(im,{20,20},{21,21},{22,22},red); CHECK(im.get(21,21)==black);
        break;
    }
    case 4: {
        std::array<double,3> w{};
        CHECK(barycentric({0,0},{4,0},{0,4},{1,1},w));
        CHECK(near(w[0],.5)&&near(w[1],.25)&&near(w[2],.25));
        CHECK(barycentric({0,0},{4,0},{0,4},{4,4},w)); CHECK(w[0]<0);
        CHECK(!barycentric({0,0},{1,1},{2,2},{1,1},w));
        break;
    }
    case 5: {
        std::vector<double> depth(64*64,std::numeric_limits<double>::infinity());
        CHECK(depth_pixel(im,depth,{2,3},4,red));
        CHECK(!depth_pixel(im,depth,{2,3},5,blue));
        CHECK(depth_pixel(im,depth,{2,3},2,green));
        CHECK(!depth_pixel(im,depth,{2,3},2,blue));
        CHECK(!depth_pixel(im,depth,{-1,0},1,red));
        CHECK(im.get(2,3)==green && near(depth[3*64+2],2));
        break;
    }
    case 6: {
        Vec2 p{};
        CHECK(project({2,4,2},10,p)); CHECK(near(p.x,10)&&near(p.y,20));
        CHECK(project({2,4,4},10,p)); CHECK(near(p.x,5)&&near(p.y,10));
        CHECK(!project({1,1,0},10,p)); CHECK(!project({1,1,-1},10,p));
        break;
    }
    case 7: {
        auto p=world_to_view({5,8,12},{2,3,4});
        CHECK(near(p.x,3)&&near(p.y,5)&&near(p.z,8));
        break;
    }
    case 8: {
        CHECK(lambert(white,{0,0,2},{0,0,3})==white);
        CHECK(lambert(white,{0,0,1},{0,0,-1})==black);
        CHECK(lambert(red,{0,0,0},{0,0,1})==black);
        auto c=lambert(white,{0,0,1},{1,0,1}); CHECK(c.r>=179&&c.r<=181 && c.r==c.g && c.g==c.b);
        break;
    }
    case 9: {
        Image tex(2,2);
        tex.set(0,0,red); tex.set(1,0,green); tex.set(0,1,blue); tex.set(1,1,white);
        CHECK(sample_texture(tex,{0,0})==red);
        CHECK(sample_texture(tex,{1,0})==green);
        CHECK(sample_texture(tex,{0,1})==blue);
        CHECK(sample_texture(tex,{.9,.9})==white);
        CHECK(sample_texture(tex,{-1,2})==blue);
        break;
    }
    default: return 2;
    }
    std::cout << "Lesson " << n << " passed\n";
}
