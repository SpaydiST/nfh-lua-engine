#pragma once
#include <string_view>
#include <utility>

// Whole won games for test_real_routes: frame=order, "~" means on tiptoe.
// `test_routes DATA level_X search` looks for a new one, and
// `test_routes DATA level_X watch` plays the line you type and explains it.
inline constexpr std::pair<std::string_view,std::string_view> routeWins[]{
    {"level_pie",
     "56=act:anc/ark 93=act:anc/mum+marker 138=room:toi 189=act:toi/aftershave+superglue "
     "210=act:toi/firstaid 236=act:toi/grease+hairrestorer 258=act:toi/paperbracket "
     "291=act:toi/soapbracket 323=act:toi/toilet+toiletpaper 359=room:anc 390=room:lir 478=room:kit "
     "529=act:kit/fridge 574=act:kit/microwave+egg 630=act:kit/whippedcream+shavingfoam 686=room:lir "
     "848=room:anc 899=hide"},
    {"level_bath",
     "56=act:anc/ark 93=act:anc/mum+marker 138=room:toi 189=act:toi/firstaid 217=act:toi/paperbracket "
     "249=act:toi/soapbracket 281=act:toi/toilet+toiletpaper 317=act:toi/towel+shoepolish 353=room:anc "
     "387=room:lir 426=room:kit 477=act:kit/fridge 522=act:kit/microwave+egg 578=act:kit/trashcan "
     "617=room:lir 664=act:lir/book+glue 710=act:lir/candy+foamballs 737=room:kit 782=room:lir "
     "808=room:kit 964=room:anc 1010=room:toi 1084=act:toi/tub+hairrestorer "
     "1118=act:toi/tub_hair+emptybottle 1144=room:anc 1180=room:kit 1255=act:kit/milkbottle+fullbottle "
     "1299=room:lir 1421=room:anc 1472=hide"},
    {"level_piano",
     "56=act:anc/ark 93=act:anc/bowlingbag 122=act:anc/mum+marker 173=room:lir 230=act:lir/handyholder "
     "269=act:lir/score+marker 373=room:kit 403=act:kit/fridge 448=act:kit/microwave+egg 538=room:lir "
     "569=room:kit 700=room:anc 746=act:anc/flower+cheese 818=act:anc/phone+handy 848=room:toi "
     "904=act:toi/paperbracket 929=act:toi/soapbracket 961=act:toi/toilet+toiletpaper 1259=room:anc "
     "1290=room:kit 1365=act:kit/football+bowling 1396=room:anc 1441=hide"},
    {"level_art",
     "56=act:anc/ark 93=act:anc/pinboard 146=room:kit 217=act:kit/potterswheel+wrench "
     "247=act:kit/stool+pins 279=act:kit/trashcan 314=room:anc 366=room:toi 440=act:toi/firstaid "
     "464=room:anc 498=room:lir 537=act:lir/footstool 592=room:bed 633=act:bed/magnesiumbottle "
     "679=act:bed/camera+magnesium 700=room:bal 744=act:aux+scissors 768=act:bal/picture+antispot "
     "827=room:bed 875=hide"},
    {"level_suntan",
     "56=act:anc/ark 93=room:kit 142=act:kit/fridge 186=act:kit/trashcan 217=room:lir 312=room:kit "
     "339=lay:banana@236 348=room:lir 378=room:bed 423=act:bed/bedbox 469=room:bal 515=act:bal/sunshade "
     "540=act:bal/soil 559=act:bal/suncream+honey 651=room:bed 685=room:bal 712=room:bed 738=room:lir "
     "815=room:anc 866=act:anc/pinboard 905=hide 1062=hide 1083=room:toi 1131=act:toi/firstaid_locked+key "
     "1140=act:toi/firstaid 1158=act:toi/toothbrushset+brush 1284=room:anc 1319=hide 1362=hide "
     "1383=room:kit 1448=act:kit/coffeebox+soil 1491=room:anc 1536=hide 1605=hide 1712=room:lir "
     "1766=room:bed 1817=room:bal 1878=act:bal/foldingchair+pins 1897=room:bed 1930=hide 2405=hide "
     "2411=room:lir 2464=room:anc 2515=act:bal/ewer+poison 2615=hide"},
    {"level_pig",
     "56=act:anc/pinboard 116=hide 155=hide 176=room:lir 230=act:lir/chemicalkit 268=act:lir/chips "
     "347=room:kit 394=act:kit/babybottle+nitro 440=act:kit/cookiebox+chips 485=act:kit/fridge "
     "529=act:kit/trashcan 560=room:anc 607=hide 837=hide 858=hide 904=hide 925=room:lir 979=room:bed "
     "1030=act:bed/bed+pins 1069=lay:banana@167 1084=room:bal 1122=act:bal/cactus 1186=room:bed "
     "1213=act:bed/alarmclock+cactus 1246=room:lir 1325=room:kit 1490=room:anc 1536=room:toi 1610=room:anc "
     "1637=hide 2390=hide 2411=room:lir 2475=~room:bed 2504=~act:bed/teeth+tabasco 2520=~room:lir "
     "2550=room:anc 2601=hide"},
    {"level_barbecue",
     "56=act:anc/pinboard 116=room:toi 155=act:toi/firstaid 179=room:anc 213=room:kit 288=act:kit/fridge "
     "332=act:kit/trashcan 364=room:lir 411=act:lir/chair+pins 444=act:lir/wine+vinegar 476=room:bed "
     "520=act:bed/extinguisher 569=room:bal 604=act:bal/beer+fuel 636=act:bal/spray+growthliquid "
     "667=room:bed 693=hide"},
    {"level_laundry",
     "56=act:anc/ark 93=hide 162=hide 183=room:lir 237=act:lir/birdpole 279=room:bed 328=room:wor "
     "366=act:wor/ark 518=room:bed 567=hide 594=hide 600=room:lir 653=act:lir/vacuum+paperknife "
     "717=room:bed 765=room:bal 826=act:bal/shovel 848=room:bed 875=hide 1044=hide 1080=hide 1087=hide "
     "1111=hide 1118=hide 1124=hide 1131=hide 1137=room:lir 1190=act:lir/lockedflower+shovel "
     "1246=act:lir/flower 1268=act:lir/carpet+soil 1298=room:kit 1350=act:kit/trashcan "
     "1384=act:kit/detergent 1495=room:anc 1539=room:bas 1596=act:bas/workbench 1659=room:anc "
     "1728=room:bas 1756=act:bas/outlet+cable 1798=act:bas/tumbledrier+tongs 1835=act:bas/wine "
     "1871=act:bas/washingmachine+winebottle 1913=room:anc 1965=hide 2020=hide 2060=room:lir 2114=room:bed "
     "2165=act:bed/ironingboard_clothes 2195=room:bal 2242=act:bal/clothes+birdfood 2306=room:bed "
     "2339=hide 2519=hide 2525=room:wor 2572=act:wor/fishfood+detergent 2633=room:bed 2667=hide"},
    {"level_fitness",
     "56=act:anc/ark 93=act:anc/bag 121=act:anc/skippingrope 171=room:bas 230=act:bas/carstuff "
     "282=act:bas/expander+rubberrope 339=act:bas/workbench 444=room:anc 513=room:lir "
     "581=act:lir/hometrainer+tongs 609=room:kit 657=act:kit/trashcan 691=room:anc 737=room:toi "
     "811=act:toi/firstaid 859=room:anc 893=room:bas 956=act:bas/outlet+cable 1030=room:anc 1074=room:lir "
     "1142=room:bed 1193=act:bed/bedbox 1239=act:bed/trampoline+spring 1262=room:bal 1308=act:bal/saw "
     "1330=room:bed 1357=room:wor 1413=act:wor/book+knotbook 1445=act:wor/fishfood+steroids 1532=room:bed "
     "1568=room:lir 1617=room:anc 1668=room:kit 1748=room:lir 1793=room:bed 1856=room:lir 1904=room:anc "
     "1955=room:bas 2023=act:bas/barbell+metalsaw 2309=room:anc 2401=hide"},
    {"level_DIY",
     "56=act:anc/ark 93=room:bas 137=act:bas/heatvalve_off 189=act:bas/heatvalve_on 215=act:bas/tatter "
     "258=act:bas/valve_on 284=act:bas/workbench 338=room:anc 407=hide 454=hide 475=room:kit "
     "540=act:kit/trashcan 573=lay:marbles@16 672=room:lir 704=room:bed 749=act:bed/bedbox 795=room:bal "
     "841=act:bal/anglegrinder 869=room:bed 898=room:wor 954=act:wor/ladder+tongs 990=room:bed "
     "1028=room:lir 1067=act:lir/stoolkit+painbook 1109=room:anc 1160=hide 1239=hide 1260=room:bas "
     "1313=room:anc 1341=room:bas 1498=act:bas/outlet+cable 1541=act:bas/valve_off 1667=room:anc 1712=hide "
     "2350=hide 2371=act:anc/no_fuse+fuse 2413=hide"},
    {"level_hunter",
     "56=act:anc/ark 93=room:toi 155=act:toi/firstaid 179=room:anc 213=lay:marbles@203 229=room:lir "
     "272=room:kit 323=act:kit/trashcan 357=room:anc 403=room:bas 460=act:bas/gun+cork "
     "510=act:bas/outlet+cable 552=act:bas/rat 587=act:bas/workbench 631=room:anc 700=room:bas "
     "728=room:anc 831=room:kit 888=act:kit/polish+shoepolish 930=room:anc 974=hide 1460=hide "
     "1481=room:lir 1535=room:bed 1586=act:bed/bedbox 1632=act:bed/hat+superglue 1672=act:bed/medalbox+rat "
     "1698=act:bed/munition 1720=room:bal 1772=act:bal/woodhorn+balloon 2227=room:bed 2254=hide 2268=hide "
     "2274=room:wor 2321=room:bed 2348=room:wor 2374=act:wor/ark 2622=room:bed 2671=hide 2698=hide "
     "2704=hide 2711=hide 2717=room:lir 2770=room:anc 2821=hide 2869=hide 2890=room:bas "
     "2943=act:bas/gun_plugged+munition 2993=room:anc 3045=hide 5149=hide 5170=lay:dogwhistle@100 "
     "5255=room:lir 5298=act:lir/tabacbox+gunpowder 5342=act:lir/phono_open+nail 5396=room:anc 5450=hide"},
};
