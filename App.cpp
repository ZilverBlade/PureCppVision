#include "pch.hpp"
#include "App.hpp"


using Perspective = str;
let global DontCare = "dontcare";
let global Tourist = "tourist";
let global Student = "student";
let global Unclear = "unclear";
using Location = str;
let global OudeJan = "oudejan";
let global NieuweKerk = "nieuwekerk";
let global Raadhuis = "raadhuis";
let global Other = "other";
using Depiction = str;
let global Positive = "positive";
let global Negative = "negative";
let global  NoIntent = "nointent";
using Feature = str;
let global Water = "water";
let global NoWater = "nowater";

using Code = str;
using Tag = str;

let global rootPath = path_ R"(D:\Directories\Documents\TU Delft\Y2\MMA\Lab7&8)";
let global rootImagePath = rootPath / "imagefolders";

using db = dict<Code, dict<Perspective, dict<Location, dict<Depiction, dict<Feature, list<pair<Tag, fs::path>>>>>>>;
def BuildDatabase() returns db {
    let database = db();
    foreach dir in fs::directory_iterator(rootImagePath) then {
        if !dir.is_directory() then continue;

        foreach entry in fs::directory_iterator(dir) then {
            const imgPath = entry.path();
            const fileName = imgPath.string();
            let global re = regx_ R"(([a-z][a-z][a-z])_([a-z])_([a-z][a-z])_([a-z])_([a-z])_([a-zA-Z0-9_]*)\.([a-zA-Z0-9_]*))";
            const name = imgPath.filename().string();
            let m = std::smatch();
            std::regex_match(name, m, re);
            if m.size() <= 6 then continue;

            const vvv = m[1].str();
            const y = m[2].str();
            const xx = m[3].str();
            const z = m[4].str();
            const w = m[5].str();
            const tag = m[6].str();

            let getcode_y = lambda(const y) {
                pattern(y) {
                    match("t") return Tourist;
                    match("r") return Student;
                    match("y") return Unclear;
                    otherwise throw error(fmt("Bad pattern! {}", y));
                }
            };
            let getcode_xx = lambda(const xx) {
                pattern(xx) {
                    match("oj") return OudeJan;
                    match("nk") return NieuweKerk;
                    match("rh") return Raadhuis;
                    match("xx") return Other;
                    otherwise throw error(fmt("Bad pattern! {}", xx));
                }
            };
            let getcode_z = lambda(const z) {
                pattern(z) {
                    match("p") return Positive;
                    match("n") return Negative;
                    match("z") return NoIntent;
                    otherwise throw error(fmt("Bad pattern! {}", z));
                }
            };
            let getcode_w = lambda(const w) {
                pattern(w) {
                    match("w") return Water;
                    match("m") return NoWater;
                    otherwise return NoWater;
                }
            };

            database[vvv][getcode_y(y)][getcode_xx(xx)][getcode_z(z)][getcode_w(w)].append(pair(tag, imgPath));
        }
    }
    return database;
}
struct join_data {
    Code c = DontCare;
    Perspective p = DontCare;
    Location l = DontCare;
    Depiction d = DontCare;
    Feature f = DontCare;
};
let global SearchDatabase = lambda(const database, const jDat) {
    let join = lambda(const j) {
        let total_satisfying_entries = 0;
        list<pair<Tag, fs::path>> matched_tags;

        foreach[code, persp_map] in database then{
            if !j.c.empty() && j.c != DontCare && j.c != code then continue;

            foreach[persp, loc_map] in persp_map then {
                if j.p != DontCare && j.p != persp then continue;

                foreach[loc, dep_map] in loc_map then {
                    if j.l != DontCare && j.l != loc then continue;

                    foreach[dep, feat_map] in dep_map then {
                        if j.d != DontCare && j.d != dep then continue;

                        foreach[feat, tags] in feat_map then {
                            if j.f != DontCare && j.f != feat then continue;

                            total_satisfying_entries += tags.size();

                            matched_tags.insert(matched_tags.end(), tags.begin(), tags.end());
                        }
                    }
                }
            }
        }
        return pair{ total_satisfying_entries, matched_tags };
    };

    let[num_entries, matches] = join(jDat);

    print("{} matches with Code {} Perspective {} Location {} Depiction {} Feature {}",
        num_entries, jDat.c, jDat.p, jDat.l, jDat.d, jDat.f);

    foreach[tag, path] in matches then
        print("- match {}", tag);
};

def App::Run() returns void {
    const database = BuildDatabase();


}