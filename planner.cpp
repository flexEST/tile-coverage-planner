#include <algorithm>
#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using Num = long long;
struct Axis { Num count, start, end; };
Num ceil_div(Num a, Num b) { return a/b + (a%b != 0); }
Axis axis(Num length, Num tile, Num grout, bool centered) {
    Num count = ceil_div(length+grout, tile+grout);
    if (count == 1) return {1,length,length};
    Num end=length-(count-1)*(tile+grout);
    if (!centered) return {count,tile,end};
    Num edge_total=tile+end;
    return {count,edge_total/2,ceil_div(edge_total,2)};
}
Num parse(const char* raw, Num min, Num max) {
    std::string s(raw);
    Num n=0;
    auto result=std::from_chars(s.data(),s.data()+s.size(),n);
    if (result.ec!=std::errc{} || result.ptr!=s.data()+s.size() || n<min || n>max)
        throw std::runtime_error("invalid numeric argument: "+s);
    return n;
}
void usage(std::ostream& out) {
    out << "Usage: tile-plan WIDTH HEIGHT TILE_WIDTH TILE_HEIGHT GROUT PER_BOX WASTE_PERCENT MIN_EDGE\n";
}
int main(int argc,char** argv) {
    if (argc==2 && std::string(argv[1])=="--help") { usage(std::cout); return 0; }
    if (argc!=9) { usage(std::cerr); return 2; }
    try {
        const Num w=parse(argv[1],1,1000000), h=parse(argv[2],1,1000000);
        const Num a=parse(argv[3],1,1000000), b=parse(argv[4],1,1000000);
        const Num g=parse(argv[5],0,std::min(a,b)-1), p=parse(argv[6],1,1000000);
        const Num waste=parse(argv[7],0,100), min_edge=parse(argv[8],0,1000000);
        std::cout << "orientation\tstart\tcolumns\trows\tleft_mm\tright_mm\ttop_mm\tbottom_mm"
                     "\tfull_tiles\tcut_tiles\tmin_edge_mm\tboxes\tstatus\n";
        for (bool rotate : {false,true}) {
            if (rotate && a==b) continue;
            Num tx=rotate?b:a, ty=rotate?a:b;
            for (bool cx : {false,true}) for (bool cy : {false,true}) {
                Axis x=axis(w,tx,g,cx),y=axis(h,ty,g,cy);
                std::cout<<(rotate?"rotated":"normal")<<'\t'<<(cx?"center":"edge")<<'-'<<(cy?"center":"edge");
                if (std::min({x.start,x.end,y.start,y.end}) <= 0) {
                    std::cout<<"\t-\t-\t-\t-\t-\t-\t-\t-\t-\t-\tedge-in-joint\n";
                    continue;
                }
                auto full_axis=[](Axis z,Num dim){
                    if (z.count==1) return Num(z.start==dim);
                    return z.count-2+(z.start==dim)+(z.end==dim);
                };
                Num cells=x.count*y.count,full=full_axis(x,tx)*full_axis(y,ty);
                Num smallest=std::min({x.start,x.end,y.start,y.end});
                Num boxes=ceil_div(ceil_div(cells*(100+waste),100),p);
                std::cout<<'\t'<<x.count<<'\t'<<y.count<<'\t'<<x.start<<'\t'<<x.end
                    <<'\t'<<y.start<<'\t'<<y.end<<'\t'<<full<<'\t'<<cells-full
                    <<'\t'<<smallest<<'\t'<<boxes<<'\t'<<(smallest<min_edge?"sliver":"ok")<<'\n';
            }
        }
    } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 2; }
}
