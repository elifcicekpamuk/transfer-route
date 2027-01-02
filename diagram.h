#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <utility>

inline std::string xml(const std::string& input) {
    std::string out;
    for (char c : input) {
        if (c=='<') out+="&lt;";
        else if (c=='>') out+="&gt;";
        else if (c=='&') out+="&amp;";
        else out+=c;
    }
    return out;
}

inline void diagram(const std::string& start,
                    const std::vector<std::pair<std::string,std::string>>& legs,
                    long long cost, int penalty) {
    using std::cout;
    int height=150+100*legs.size();
    cout<<"<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 580 "<<height
        <<"' font-family='sans-serif' fill='#153042'>\n"
        <<"<rect width='100%' height='100%' rx='20' fill='#f1f6f6'/>\n"
        <<"<text x='28' y='40' font-size='22' font-weight='bold'>Trip · "<<cost<<" min</text>\n";
    std::string previous;
    for (size_t i=0;i<=legs.size();++i) {
        int y=92+100*i;
        bool change=i && i<legs.size() && legs[i].second!=previous;
        if(i<legs.size()){
            previous=legs[i].second;
            auto color=previous=="Green"?"#007962":previous=="Red"?"#c24837":"#265ac2";
            cout<<"<path d='M44 "<<y<<"v100' stroke='"<<color<<"' stroke-width='8'/>\n"
                <<"<text x='70' y='"<<y+55<<"' fill='"<<color<<"'>"<<xml(previous)<<"</text>\n";
        }
        cout<<"<circle cx='44' cy='"<<y<<"' r='12' fill='white' stroke='#153042' stroke-width='4'/>\n"
            <<"<text x='70' y='"<<y+6<<"' font-size='19' font-weight='bold'>"
            <<xml(i?legs[i-1].first:start)<<"</text>\n";
        if(change) cout<<"<text x='335' y='"<<y+5<<"' fill='#984329'>Transfer +"<<penalty<<" min</text>\n";
    }
    cout<<"</svg>\n";
}
