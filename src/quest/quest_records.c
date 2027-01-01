/* ov00 .rodata 0x02206790-0x0220930C: the quests, data only, in the order of their numbers. The compiler sorts the lists by size, so
 * their addresses follow another order; gMapBackColors and the records, which nothing in this file uses, stand behind them. That needs
 * -ipa file, and it is why this is a file of its own and not a part of quests.c.
 * The comments in quests.c and quest.h say more about the fields. */
#include "types.h"
#include "shared/quest.h"

/* ---- tables ---- */

/* 0x02207978 the colours behind the maps; the script commands map_load_main and map_load_sub take them from here */
const u16 gMapBackColors[10] = { 0x7D4E, 0x3C06, 0x080A, 0x7B06, 0x7EB6, 0x628F, 0x4546, 0x3484, 0x1C21, 0x2425 };

/* The steps of quests 0 to 95: part, text, flag. One quest a line, also where the line gets long */

/* 0x02207540 */
const QuestStep sQuest0Steps[7] = { {1, 9175, 102}, {2, 9176, 107}, {3, 9177, 108}, {4, 9178, 112}, {5, 9179, 114}, {6, 9180, 124}, {7, 9181, 126} };
/* 0x02206C24 */
const QuestStep sQuest1Steps[3] = { {1, 9182, 143}, {2, 9183, 145}, {3, 9184, 148} };
/* 0x02206CFC */
const QuestStep sQuest2Steps[4] = { {1, 9185, 163}, {2, 9186, 166}, {3, 9187, 170}, {4, 9188, 171} };
/* 0x02206D14 */
const QuestStep sQuest3Steps[4] = { {1, 9189, 183}, {2, 9190, 185}, {3, 9191, 190}, {4, 9192, 191} };
/* 0x02206FB4 */
const QuestStep sQuest4Steps[4] = { {1, 9193, 203}, {2, 9194, 209}, {3, 9195, 210}, {4, 9196, 211} };
/* 0x02206D2C */
const QuestStep sQuest5Steps[4] = { {1, 9197, 223}, {2, 9198, 227}, {3, 9199, 230}, {4, 9200, 231} };
/* 0x02206D44 */
const QuestStep sQuest6Steps[4] = { {1, 9201, 243}, {2, 9202, 247}, {3, 9203, 250}, {4, 9204, 251} };
/* 0x02207060 */
const QuestStep sQuest7Steps[5] = { {1, 9205, 263}, {2, 9206, 264}, {3, 9207, 269}, {4, 9208, 270}, {5, 9209, 271} };
/* 0x02206D5C */
const QuestStep sQuest8Steps[4] = { {1, 9210, 283}, {2, 9211, 287}, {3, 9212, 290}, {4, 9213, 291} };
/* 0x0220756A */
const QuestStep sQuest9Steps[7] = { {1, 9214, 303}, {2, 9215, 304}, {3, 9216, 306}, {4, 9217, 307}, {5, 9218, 308}, {6, 9219, 310}, {7, 9220, 311} };
/* 0x02206D74 */
const QuestStep sQuest10Steps[4] = { {1, 9221, 323}, {2, 9222, 324}, {3, 9223, 330}, {4, 9224, 331} };
/* 0x02206D8C */
const QuestStep sQuest11Steps[4] = { {1, 9225, 343}, {2, 9226, 344}, {3, 9227, 350}, {4, 9228, 351} };
/* 0x02207766 */
const QuestStep sQuest12Steps[8] = { {1, 9229, 393}, {2, 9230, 395}, {2, 9231, 396}, {3, 9232, 400}, {4, 9233, 401}, {5, 9234, 402}, {6, 9235, 413}, {7, 9236, 415} };
/* 0x02206C36 */
const QuestStep sQuest13Steps[3] = { {1, 9237, 425}, {2, 9238, 427}, {3, 9239, 430} };
/* 0x02206DA4 */
const QuestStep sQuest14Steps[4] = { {1, 9240, 445}, {2, 9241, 448}, {3, 9242, 452}, {4, 9243, 453} };
/* 0x02206DBC */
const QuestStep sQuest15Steps[4] = { {1, 9244, 463}, {2, 9245, 465}, {3, 9246, 470}, {4, 9247, 471} };
/* 0x02206EF4 */
const QuestStep sQuest16Steps[4] = { {1, 9248, 483}, {2, 9249, 489}, {3, 9250, 490}, {4, 9251, 491} };
/* 0x02206DD4 */
const QuestStep sQuest17Steps[4] = { {1, 9252, 503}, {2, 9253, 507}, {3, 9254, 510}, {4, 9255, 511} };
/* 0x02206DEC */
const QuestStep sQuest18Steps[4] = { {1, 9256, 523}, {2, 9257, 527}, {3, 9258, 530}, {4, 9259, 531} };
/* 0x0220707E */
const QuestStep sQuest19Steps[5] = { {1, 9260, 543}, {2, 9261, 544}, {3, 9262, 549}, {4, 9263, 550}, {5, 9264, 551} };
/* 0x02206E1C */
const QuestStep sQuest20Steps[4] = { {1, 9265, 563}, {2, 9266, 567}, {3, 9267, 570}, {4, 9268, 571} };
/* 0x02207594 */
const QuestStep sQuest21Steps[7] = { {1, 9269, 583}, {2, 9270, 584}, {3, 9271, 586}, {4, 9272, 587}, {5, 9273, 588}, {6, 9274, 590}, {7, 9275, 591} };
/* 0x02206E34 */
const QuestStep sQuest22Steps[4] = { {1, 9276, 603}, {2, 9277, 604}, {3, 9278, 610}, {4, 9279, 611} };
/* 0x02206E4C */
const QuestStep sQuest23Steps[4] = { {1, 9280, 623}, {2, 9281, 624}, {3, 9282, 630}, {4, 9283, 631} };
/* 0x02206FCC */
const QuestStep sQuest24Steps[4] = { {1, 9284, 663}, {2, 9285, 669}, {3, 9286, 670}, {4, 9287, 671} };
/* 0x02206E64 */
const QuestStep sQuest25Steps[4] = { {1, 9288, 673}, {2, 9289, 679}, {3, 9290, 680}, {4, 9291, 681} };
/* 0x022072B8 */
const QuestStep sQuest26Steps[6] = { {1, 9292, 683}, {2, 9293, 684}, {3, 9294, 685}, {4, 9295, 689}, {5, 9296, 690}, {6, 9297, 691} };
/* 0x0220709C */
const QuestStep sQuest27Steps[5] = { {1, 9298, 693}, {2, 9299, 694}, {2, 9300, 699}, {3, 9301, 700}, {4, 9302, 701} };
/* 0x022075BE */
const QuestStep sQuest28Steps[7] = { {1, 9303, 703}, {2, 9304, 704}, {3, 9305, 705}, {4, 9306, 706}, {5, 9307, 709}, {6, 9308, 710}, {7, 9309, 711} };
/* 0x022070BA */
const QuestStep sQuest29Steps[5] = { {1, 9310, 713}, {2, 9311, 714}, {3, 9312, 719}, {4, 9313, 720}, {5, 9314, 721} };
/* 0x022072DC */
const QuestStep sQuest30Steps[6] = { {1, 9315, 723}, {2, 9316, 725}, {3, 9317, 726}, {4, 9318, 729}, {5, 9319, 730}, {6, 9320, 731} };
/* 0x02207796 */
const QuestStep sQuest31Steps[8] = { {1, 9321, 733}, {2, 9322, 734}, {3, 9323, 735}, {4, 9324, 736}, {5, 9325, 737}, {6, 9326, 739}, {7, 9327, 740}, {8, 9328, 741} };
/* 0x0220702C */
const QuestStep sQuest32Steps[4] = { {1, 9329, 743}, {2, 9330, 749}, {3, 9331, 750}, {4, 9332, 751} };
/* 0x02206E7C */
const QuestStep sQuest33Steps[4] = { {1, 9333, 763}, {2, 9334, 769}, {3, 9335, 770}, {4, 9336, 771} };
/* 0x022070D8 */
const QuestStep sQuest34Steps[5] = { {1, 9337, 773}, {2, 9338, 778}, {3, 9339, 779}, {4, 9340, 780}, {5, 9341, 781} };
/* 0x02207300 */
const QuestStep sQuest35Steps[6] = { {1, 9342, 783}, {2, 9343, 784}, {3, 9344, 785}, {3, 9345, 789}, {4, 9346, 790}, {5, 9347, 791} };
/* 0x022070F6 */
const QuestStep sQuest36Steps[5] = { {1, 9348, 793}, {2, 9349, 794}, {3, 9350, 799}, {4, 9351, 800}, {5, 9352, 801} };
/* 0x02207324 */
const QuestStep sQuest37Steps[6] = { {1, 9353, 803}, {2, 9354, 804}, {3, 9355, 805}, {4, 9356, 809}, {5, 9357, 810}, {6, 9358, 811} };
/* 0x022077C6 */
const QuestStep sQuest38Steps[8] = { {1, 9359, 813}, {2, 9360, 814}, {3, 9361, 815}, {4, 9362, 816}, {5, 9363, 817}, {6, 9364, 819}, {7, 9365, 820}, {8, 9366, 821} };
/* 0x02207348 */
const QuestStep sQuest39Steps[6] = { {1, 9367, 823}, {2, 9368, 824}, {3, 9369, 825}, {4, 9370, 829}, {5, 9371, 830}, {6, 9372, 831} };
/* 0x0220736C */
const QuestStep sQuest40Steps[6] = { {1, 9373, 833}, {2, 9374, 834}, {3, 9375, 835}, {4, 9376, 839}, {5, 9377, 840}, {6, 9378, 841} };
/* 0x022075E8 */
const QuestStep sQuest41Steps[7] = { {1, 9379, 843}, {2, 9380, 844}, {3, 9381, 845}, {4, 9382, 846}, {5, 9383, 849}, {6, 9384, 850}, {7, 9385, 851} };
/* 0x02207114 */
const QuestStep sQuest42Steps[5] = { {1, 9386, 863}, {2, 9387, 864}, {3, 9388, 869}, {4, 9389, 870}, {5, 9390, 871} };
/* 0x02206E94 */
const QuestStep sQuest43Steps[4] = { {1, 9391, 873}, {2, 9392, 879}, {3, 9393, 880}, {4, 9394, 881} };
/* 0x022077F6 */
const QuestStep sQuest44Steps[8] = { {1, 9395, 883}, {2, 9396, 884}, {3, 9397, 885}, {4, 9398, 886}, {5, 9399, 887}, {6, 9400, 889}, {7, 9401, 890}, {8, 9402, 891} };
/* 0x02207390 */
const QuestStep sQuest45Steps[6] = { {1, 9403, 893}, {2, 9404, 894}, {3, 9405, 896}, {4, 9406, 899}, {5, 9407, 900}, {6, 9408, 901} };
/* 0x02207132 */
const QuestStep sQuest46Steps[5] = { {1, 9409, 903}, {2, 9410, 904}, {3, 9411, 909}, {4, 9412, 910}, {5, 9413, 911} };
/* 0x02206EAC */
const QuestStep sQuest47Steps[4] = { {1, 9414, 913}, {2, 9415, 919}, {3, 9416, 920}, {4, 9417, 921} };
/* 0x02207150 */
const QuestStep sQuest48Steps[5] = { {1, 9418, 923}, {2, 9419, 926}, {3, 9420, 929}, {4, 9421, 930}, {5, 9422, 931} };
/* 0x02207612 */
const QuestStep sQuest49Steps[7] = { {1, 9423, 933}, {2, 9424, 934}, {3, 9425, 935}, {4, 9426, 936}, {5, 9427, 939}, {6, 9428, 940}, {7, 9429, 941} };
/* 0x02206EC4 */
const QuestStep sQuest50Steps[4] = { {1, 9430, 943}, {2, 9431, 949}, {3, 9432, 950}, {4, 9433, 951} };
/* 0x02206EDC */
const QuestStep sQuest51Steps[4] = { {1, 9434, 963}, {2, 9435, 969}, {3, 9436, 970}, {4, 9437, 971} };
/* 0x0220716E */
const QuestStep sQuest52Steps[5] = { {1, 9438, 973}, {2, 9439, 974}, {3, 9440, 979}, {4, 9441, 980}, {5, 9442, 981} };
/* 0x022073B4 */
const QuestStep sQuest53Steps[6] = { {1, 9443, 983}, {2, 9444, 984}, {3, 9445, 985}, {4, 9446, 989}, {5, 9447, 990}, {6, 9448, 991} };
/* 0x0220718C */
const QuestStep sQuest54Steps[5] = { {1, 9449, 993}, {2, 9450, 994}, {3, 9451, 999}, {4, 9452, 1000}, {5, 9453, 1001} };
/* 0x0220763C */
const QuestStep sQuest55Steps[7] = { {1, 9454, 1003}, {2, 9455, 1004}, {3, 9456, 1005}, {3, 9457, 1006}, {4, 9458, 1009}, {5, 9459, 1010}, {6, 9460, 1011} };
/* 0x022073D8 */
const QuestStep sQuest56Steps[6] = { {1, 9461, 1013}, {2, 9462, 1014}, {3, 9463, 1015}, {4, 9464, 1019}, {5, 9465, 1020}, {6, 9466, 1021} };
/* 0x02207826 */
const QuestStep sQuest57Steps[8] = { {1, 9467, 1023}, {2, 9468, 1024}, {3, 9469, 1025}, {3, 9470, 1026}, {3, 9471, 1027}, {4, 9472, 1029}, {5, 9473, 1030}, {6, 9474, 1031} };
/* 0x02206F0C */
const QuestStep sQuest58Steps[4] = { {1, 9475, 1033}, {2, 9476, 1039}, {3, 9477, 1040}, {4, 9478, 1041} };
/* 0x02207856 */
const QuestStep sQuest59Steps[8] = { {1, 9479, 1043}, {2, 9480, 1044}, {3, 9481, 1045}, {4, 9482, 1046}, {4, 9483, 1047}, {5, 9484, 1049}, {6, 9485, 1050}, {7, 9486, 1051} };
/* 0x02206F24 */
const QuestStep sQuest60Steps[4] = { {1, 9487, 1063}, {2, 9488, 1069}, {3, 9489, 1070}, {4, 9490, 1071} };
/* 0x02206F3C */
const QuestStep sQuest61Steps[4] = { {1, 9491, 1073}, {2, 9492, 1079}, {3, 9493, 1080}, {4, 9494, 1081} };
/* 0x022073FC */
const QuestStep sQuest62Steps[6] = { {1, 9495, 1083}, {2, 9496, 1084}, {3, 9497, 1085}, {4, 9498, 1089}, {5, 9499, 1090}, {6, 9500, 1091} };
/* 0x022071AA */
const QuestStep sQuest63Steps[5] = { {1, 9501, 1093}, {2, 9502, 1094}, {3, 9503, 1099}, {4, 9504, 1100}, {5, 9505, 1101} };
/* 0x02207420 */
const QuestStep sQuest64Steps[6] = { {1, 9506, 1103}, {2, 9507, 1104}, {3, 9508, 1105}, {4, 9509, 1109}, {5, 9510, 1110}, {6, 9511, 1111} };
/* 0x022071C8 */
const QuestStep sQuest65Steps[5] = { {1, 9512, 1113}, {2, 9513, 1114}, {3, 9514, 1119}, {4, 9515, 1120}, {5, 9516, 1121} };
/* 0x02207444 */
const QuestStep sQuest66Steps[6] = { {1, 9517, 1123}, {2, 9518, 1125}, {3, 9519, 1126}, {4, 9520, 1129}, {5, 9521, 1130}, {6, 9522, 1131} };
/* 0x02207666 */
const QuestStep sQuest67Steps[7] = { {1, 9523, 1133}, {2, 9524, 1134}, {3, 9525, 1135}, {4, 9526, 1136}, {5, 9527, 1139}, {6, 9528, 1140}, {7, 9529, 1141} };
/* 0x02207886 */
const QuestStep sQuest68Steps[8] = { {1, 9530, 1143}, {2, 9531, 1144}, {3, 9532, 1145}, {4, 9533, 1146}, {4, 9534, 1147}, {5, 9535, 1149}, {6, 9536, 1150}, {7, 9537, 1151} };
/* 0x02206F54 */
const QuestStep sQuest69Steps[4] = { {1, 9538, 1163}, {2, 9539, 1169}, {3, 9540, 1170}, {4, 9541, 1171} };
/* 0x022071E6 */
const QuestStep sQuest70Steps[5] = { {1, 9542, 1173}, {2, 9543, 1174}, {3, 9544, 1179}, {4, 9545, 1180}, {5, 9546, 1181} };
/* 0x02207468 */
const QuestStep sQuest71Steps[6] = { {1, 9547, 1183}, {2, 9548, 1184}, {3, 9549, 1185}, {4, 9550, 1189}, {5, 9551, 1190}, {6, 9552, 1191} };
/* 0x0220748C */
const QuestStep sQuest72Steps[6] = { {1, 9553, 1193}, {2, 9554, 1194}, {3, 9555, 1196}, {4, 9556, 1199}, {5, 9557, 1200}, {6, 9558, 1201} };
/* 0x02207690 */
const QuestStep sQuest73Steps[7] = { {1, 9559, 1203}, {2, 9560, 1204}, {3, 9561, 1205}, {3, 9562, 1206}, {4, 9563, 1209}, {5, 9564, 1210}, {6, 9565, 1211} };
/* 0x022078B6 */
const QuestStep sQuest74Steps[8] = { {1, 9566, 1213}, {2, 9567, 1214}, {3, 9568, 1215}, {4, 9569, 1216}, {5, 9570, 1217}, {6, 9571, 1219}, {7, 9572, 1220}, {8, 9573, 1221} };
/* 0x022078E6 */
const QuestStep sQuest75Steps[8] = { {1, 9574, 1223}, {2, 9575, 1224}, {3, 9576, 1225}, {3, 9577, 1226}, {3, 9578, 1227}, {4, 9579, 1229}, {5, 9580, 1230}, {6, 9581, 1231} };
/* 0x022074B0 */
const QuestStep sQuest76Steps[6] = { {1, 9582, 1233}, {2, 9583, 1234}, {3, 9584, 1235}, {4, 9585, 1239}, {5, 9586, 1240}, {6, 9587, 1241} };
/* 0x02206F6C */
const QuestStep sQuest77Steps[4] = { {1, 9588, 1243}, {2, 9589, 1249}, {3, 9590, 1250}, {4, 9591, 1251} };
/* 0x02206F84 */
const QuestStep sQuest78Steps[4] = { {1, 9592, 1263}, {2, 9593, 1269}, {3, 9594, 1270}, {4, 9595, 1271} };
/* 0x02206F9C */
const QuestStep sQuest79Steps[4] = { {1, 9596, 1273}, {2, 9597, 1279}, {3, 9598, 1280}, {4, 9599, 1281} };
/* 0x022074D4 */
const QuestStep sQuest80Steps[6] = { {1, 9600, 1283}, {2, 9601, 1284}, {3, 9602, 1285}, {3, 9603, 1289}, {4, 9604, 1290}, {5, 9605, 1291} };
/* 0x02207204 */
const QuestStep sQuest81Steps[5] = { {1, 9606, 1293}, {2, 9607, 1294}, {3, 9608, 1299}, {4, 9609, 1300}, {5, 9610, 1301} };
/* 0x02207222 */
const QuestStep sQuest82Steps[5] = { {1, 9611, 1303}, {2, 9612, 1304}, {3, 9613, 1309}, {4, 9614, 1310}, {5, 9615, 1311} };
/* 0x022074F8 */
const QuestStep sQuest83Steps[6] = { {1, 9616, 1313}, {2, 9617, 1314}, {3, 9618, 1315}, {4, 9619, 1319}, {5, 9620, 1320}, {6, 9621, 1321} };
/* 0x0220751C */
const QuestStep sQuest84Steps[6] = { {1, 9622, 1323}, {2, 9623, 1324}, {3, 9624, 1325}, {4, 9625, 1329}, {5, 9626, 1330}, {6, 9627, 1331} };
/* 0x02207916 */
const QuestStep sQuest85Steps[8] = { {1, 9628, 1333}, {2, 9629, 1334}, {3, 9630, 1335}, {4, 9631, 1336}, {5, 9632, 1337}, {6, 9633, 1339}, {7, 9634, 1340}, {8, 9635, 1341} };
/* 0x022076BA */
const QuestStep sQuest86Steps[7] = { {1, 9636, 1343}, {2, 9637, 1344}, {3, 9638, 1345}, {4, 9639, 1346}, {5, 9640, 1349}, {6, 9641, 1350}, {7, 9642, 1351} };
/* 0x02207240 */
const QuestStep sQuest87Steps[5] = { {1, 9643, 1363}, {2, 9644, 1364}, {3, 9645, 1369}, {4, 9646, 1370}, {5, 9647, 1371} };
/* 0x0220725E */
const QuestStep sQuest88Steps[5] = { {1, 9648, 1373}, {2, 9649, 1378}, {3, 9650, 1379}, {4, 9651, 1380}, {5, 9652, 1381} };
/* 0x02207946 */
const QuestStep sQuest89Steps[8] = { {1, 9653, 1383}, {2, 9654, 1384}, {3, 9655, 1385}, {4, 9656, 1386}, {5, 9657, 1387}, {6, 9658, 1389}, {7, 9659, 1390}, {8, 9660, 1391} };
/* 0x0220727C */
const QuestStep sQuest90Steps[5] = { {1, 9661, 1393}, {2, 9662, 1394}, {2, 9663, 1399}, {3, 9664, 1400}, {4, 9665, 1401} };
/* 0x022076E4 */
const QuestStep sQuest91Steps[7] = { {1, 9666, 1403}, {2, 9667, 1404}, {3, 9668, 1405}, {4, 9669, 1406}, {5, 9670, 1409}, {6, 9671, 1410}, {7, 9672, 1411} };
/* 0x02206FE4 */
const QuestStep sQuest92Steps[4] = { {1, 9673, 1413}, {2, 9674, 1419}, {3, 9675, 1420}, {4, 9676, 1421} };
/* 0x0220729A */
const QuestStep sQuest93Steps[5] = { {1, 9677, 1423}, {2, 9678, 1426}, {3, 9679, 1429}, {4, 9680, 1430}, {5, 9681, 1431} };
/* 0x02206FFC */
const QuestStep sQuest94Steps[4] = { {1, 9682, 1433}, {2, 9683, 1439}, {3, 9684, 1440}, {4, 9685, 1441} };
/* 0x02207014 */
const QuestStep sQuest95Steps[4] = { {1, 9686, 1443}, {2, 9687, 1449}, {3, 9688, 1450}, {4, 9689, 1451} };

/* The blocked ways (flag, on) and the key items (numbers of items) of quests 0 to 95; a quest without them has no list */

/* 0x022067A0 */
const s16 sQuest0KeyItems[2] = { 297, -1 };
/* 0x02206BC4 */
const WayBlockChange sQuest1WayBlocks[4] = { {3712, 1}, {3849, 0}, {3850, 0}, {-1, -1} };
/* 0x02206BD4 */
const WayBlockChange sQuest2WayBlocks[4] = { {3745, 1}, {3743, 1}, {3876, 1}, {-1, -1} };
/* 0x02206930 */
const WayBlockChange sQuest3WayBlocks[2] = { {3854, 0}, {-1, -1} };
/* 0x0220680C */
const s16 sQuest3KeyItems[2] = { 298, -1 };
/* 0x02206950 */
const WayBlockChange sQuest4WayBlocks[2] = { {3855, 0}, {-1, -1} };
/* 0x02206AB8 */
const WayBlockChange sQuest5WayBlocks[3] = { {3859, 1}, {3854, 1}, {-1, -1} };
/* 0x022067C8 */
const s16 sQuest5KeyItems[2] = { 299, -1 };
/* 0x02206960 */
const WayBlockChange sQuest6WayBlocks[2] = { {3792, 1}, {-1, -1} };
/* 0x0220681E */
const s16 sQuest6KeyItems[3] = { 300, 301, -1 };
/* 0x02206AD0 */
const WayBlockChange sQuest7WayBlocks[3] = { {3864, 0}, {3865, 0}, {-1, -1} };
/* 0x022067B8 */
const s16 sQuest7KeyItems[2] = { 302, -1 };
/* 0x02206900 */
const WayBlockChange sQuest8WayBlocks[2] = { {3866, 0}, {-1, -1} };
/* 0x02206970 */
const WayBlockChange sQuest9WayBlocks[2] = { {3843, 1}, {-1, -1} };
/* 0x0220687E */
const s16 sQuest9KeyItems[3] = { 304, 306, -1 };
/* 0x0220773A */
const WayBlockChange sQuest10WayBlocks[11] = { {3845, 1}, {3889, 1}, {3890, 1}, {3891, 1}, {3892, 1}, {3893, 1}, {3894, 1}, {3895, 1}, {3896, 1}, {3861, 0}, {-1, -1} };
/* 0x0220679C */
const s16 sQuest12KeyItems[2] = { 297, -1 };
/* 0x02206958 */
const WayBlockChange sQuest13WayBlocks[2] = { {3851, 0}, {-1, -1} };
/* 0x02206C04 */
const WayBlockChange sQuest14WayBlocks[4] = { {3745, 1}, {3743, 1}, {3876, 1}, {-1, -1} };
/* 0x02206990 */
const WayBlockChange sQuest15WayBlocks[2] = { {3854, 0}, {-1, -1} };
/* 0x02206790 */
const s16 sQuest15KeyItems[2] = { 298, -1 };
/* 0x02206938 */
const WayBlockChange sQuest16WayBlocks[2] = { {3855, 0}, {-1, -1} };
/* 0x02206AE8 */
const WayBlockChange sQuest17WayBlocks[3] = { {3859, 1}, {3854, 1}, {-1, -1} };
/* 0x022067A8 */
const s16 sQuest17KeyItems[2] = { 299, -1 };
/* 0x022068A8 */
const WayBlockChange sQuest18WayBlocks[2] = { {3793, 1}, {-1, -1} };
/* 0x02206890 */
const s16 sQuest18KeyItems[3] = { 300, 303, -1 };
/* 0x022069B0 */
const WayBlockChange sQuest19WayBlocks[3] = { {3864, 0}, {3865, 0}, {-1, -1} };
/* 0x022068E0 */
const WayBlockChange sQuest20WayBlocks[2] = { {3866, 0}, {-1, -1} };
/* 0x022068D0 */
const WayBlockChange sQuest21WayBlocks[2] = { {3844, 1}, {-1, -1} };
/* 0x02206848 */
const s16 sQuest21KeyItems[3] = { 305, 306, -1 };
/* 0x0220770E */
const WayBlockChange sQuest22WayBlocks[11] = { {3845, 1}, {3889, 1}, {3890, 1}, {3891, 1}, {3892, 1}, {3893, 1}, {3894, 1}, {3895, 1}, {3896, 1}, {3861, 0}, {-1, -1} };
/* 0x022069D4 */
const WayBlockChange sQuest24WayBlocks[3] = { {3727, 1}, {3728, 1}, {-1, -1} };
/* 0x02206C48 */
const WayBlockChange sQuest25WayBlocks[5] = { {3712, 1}, {3715, 1}, {3849, 0}, {3850, 0}, {-1, -1} };
/* 0x02206A04 */
const WayBlockChange sQuest26WayBlocks[3] = { {3736, 1}, {3852, 0}, {-1, -1} };
/* 0x02206872 */
const s16 sQuest26KeyItems[3] = { 317, 318, -1 };
/* 0x02206BA4 */
const WayBlockChange sQuest27WayBlocks[4] = { {3836, 1}, {3878, 1}, {3874, 1}, {-1, -1} };
/* 0x02206860 */
const s16 sQuest27KeyItems[3] = { 319, 320, -1 };
/* 0x02206E04 */
const WayBlockChange sQuest28WayBlocks[6] = { {3771, 1}, {3837, 1}, {3774, 1}, {3775, 1}, {3838, 1}, {-1, -1} };
/* 0x02206794 */
const s16 sQuest28KeyItems[2] = { 321, -1 };
/* 0x02206978 */
const WayBlockChange sQuest29WayBlocks[2] = { {3791, 1}, {-1, -1} };
/* 0x02206C98 */
const WayBlockChange sQuest30WayBlocks[5] = { {3800, 1}, {3801, 1}, {3803, 1}, {3805, 1}, {-1, -1} };
/* 0x022067C0 */
const s16 sQuest30KeyItems[2] = { 322, -1 };
/* 0x02206AF4 */
const WayBlockChange sQuest31WayBlocks[4] = { {3855, 0}, {3878, 1}, {3874, 1}, {-1, -1} };
/* 0x022067BC */
const s16 sQuest31KeyItems[2] = { 323, -1 };
/* 0x02206A1C */
const WayBlockChange sQuest32WayBlocks[3] = { {3817, 1}, {3867, 0}, {-1, -1} };
/* 0x022067F8 */
const s16 sQuest33KeyItems[2] = { 324, -1 };
/* 0x02206B04 */
const WayBlockChange sQuest34WayBlocks[4] = { {3738, 1}, {3739, 1}, {3740, 1}, {-1, -1} };
/* 0x022067FC */
const s16 sQuest34KeyItems[2] = { 325, -1 };
/* 0x02206AAC */
const WayBlockChange sQuest35WayBlocks[3] = { {3746, 1}, {3748, 1}, {-1, -1} };
/* 0x02206810 */
const s16 sQuest35KeyItems[2] = { 326, -1 };
/* 0x02206B24 */
const WayBlockChange sQuest36WayBlocks[4] = { {3760, 1}, {3761, 1}, {3856, 0}, {-1, -1} };
/* 0x02206824 */
const s16 sQuest37KeyItems[3] = { 327, 328, -1 };
/* 0x02206AA0 */
const WayBlockChange sQuest38WayBlocks[3] = { {3793, 1}, {3861, 0}, {-1, -1} };
/* 0x02206830 */
const s16 sQuest38KeyItems[3] = { 329, 330, -1 };
/* 0x02206A28 */
const WayBlockChange sQuest39WayBlocks[3] = { {3774, 1}, {3775, 1}, {-1, -1} };
/* 0x022069E0 */
const WayBlockChange sQuest40WayBlocks[3] = { {3760, 1}, {3761, 1}, {-1, -1} };
/* 0x0220683C */
const s16 sQuest40KeyItems[3] = { 331, 332, -1 };
/* 0x02206B54 */
const WayBlockChange sQuest41WayBlocks[4] = { {3818, 1}, {3819, 1}, {3822, 1}, {-1, -1} };
/* 0x0220686C */
const s16 sQuest41KeyItems[3] = { 333, 334, -1 };
/* 0x02206928 */
const WayBlockChange sQuest42WayBlocks[2] = { {3709, 1}, {-1, -1} };
/* 0x02206896 */
const s16 sQuest42KeyItems[3] = { 336, 335, -1 };
/* 0x02206808 */
const s16 sQuest43KeyItems[2] = { 337, -1 };
/* 0x02206A40 */
const WayBlockChange sQuest44WayBlocks[3] = { {3738, 1}, {3743, 1}, {-1, -1} };
/* 0x02206918 */
const s16 sQuest44KeyItems[4] = { 338, 339, 340, -1 };
/* 0x02206A58 */
const WayBlockChange sQuest45WayBlocks[3] = { {3763, 1}, {3841, 1}, {-1, -1} };
/* 0x022067AC */
const s16 sQuest45KeyItems[2] = { 341, -1 };
/* 0x02206C84 */
const WayBlockChange sQuest46WayBlocks[5] = { {3758, 1}, {3855, 0}, {3878, 1}, {3874, 1}, {-1, -1} };
/* 0x022068F8 */
const WayBlockChange sQuest47WayBlocks[2] = { {3775, 1}, {-1, -1} };
/* 0x022067B0 */
const s16 sQuest47KeyItems[2] = { 342, -1 };
/* 0x02206940 */
const WayBlockChange sQuest48WayBlocks[2] = { {3793, 1}, {-1, -1} };
/* 0x022067B4 */
const s16 sQuest48KeyItems[2] = { 343, -1 };
/* 0x02206A7C */
const WayBlockChange sQuest49WayBlocks[3] = { {3809, 1}, {3866, 0}, {-1, -1} };
/* 0x022067F0 */
const s16 sQuest49KeyItems[2] = { 344, -1 };
/* 0x02206A88 */
const WayBlockChange sQuest50WayBlocks[3] = { {3814, 1}, {3867, 0}, {-1, -1} };
/* 0x022068B8 */
const s16 sQuest50KeyItems[4] = { 345, 346, 347, -1 };
/* 0x02206CC0 */
const WayBlockChange sQuest51WayBlocks[5] = { {3716, 1}, {3718, 1}, {3720, 1}, {3721, 0}, {-1, -1} };
/* 0x022067E0 */
const s16 sQuest51KeyItems[2] = { 348, -1 };
/* 0x02206CD4 */
const WayBlockChange sQuest52WayBlocks[5] = { {3733, 1}, {3734, 1}, {3735, 1}, {3736, 1}, {-1, -1} };
/* 0x022067EC */
const s16 sQuest52KeyItems[2] = { 349, -1 };
/* 0x02206AC4 */
const WayBlockChange sQuest53WayBlocks[3] = { {3721, 0}, {3851, 0}, {-1, -1} };
/* 0x02206836 */
const s16 sQuest53KeyItems[3] = { 350, 351, -1 };
/* 0x022068C8 */
const WayBlockChange sQuest54WayBlocks[2] = { {3842, 1}, {-1, -1} };
/* 0x022067D0 */
const s16 sQuest54KeyItems[2] = { 352, -1 };
/* 0x02206980 */
const s16 sQuest55KeyItems[4] = { 353, 354, 355, -1 };
/* 0x02206988 */
const WayBlockChange sQuest56WayBlocks[2] = { {3746, 1}, {-1, -1} };
/* 0x0220682A */
const s16 sQuest56KeyItems[3] = { 356, 357, -1 };
/* 0x02206C14 */
const WayBlockChange sQuest57WayBlocks[4] = { {3800, 1}, {3806, 1}, {3783, 1}, {-1, -1} };
/* 0x022069A0 */
const s16 sQuest57KeyItems[4] = { 358, 359, 360, -1 };
/* 0x02206884 */
const s16 sQuest58KeyItems[3] = { 361, 362, -1 };
/* 0x022069BC */
const WayBlockChange sQuest59WayBlocks[3] = { {3818, 1}, {3868, 0}, {-1, -1} };
/* 0x022069EC */
const WayBlockChange sQuest60WayBlocks[3] = { {3727, 1}, {3728, 1}, {-1, -1} };
/* 0x02206800 */
const s16 sQuest61KeyItems[2] = { 363, -1 };
/* 0x022069C8 */
const WayBlockChange sQuest62WayBlocks[3] = { {3736, 1}, {3852, 0}, {-1, -1} };
/* 0x022068A2 */
const s16 sQuest62KeyItems[3] = { 364, 365, -1 };
/* 0x022068D8 */
const WayBlockChange sQuest63WayBlocks[2] = { {3766, 1}, {-1, -1} };
/* 0x022068C0 */
const WayBlockChange sQuest64WayBlocks[2] = { {3860, 0}, {-1, -1} };
/* 0x02206842 */
const s16 sQuest64KeyItems[3] = { 366, 367, -1 };
/* 0x022068E8 */
const WayBlockChange sQuest65WayBlocks[2] = { {3792, 1}, {-1, -1} };
/* 0x02206920 */
const WayBlockChange sQuest66WayBlocks[2] = { {3804, 1}, {-1, -1} };
/* 0x02206798 */
const s16 sQuest66KeyItems[2] = { 368, -1 };
/* 0x022068F0 */
const WayBlockChange sQuest67WayBlocks[2] = { {3812, 1}, {-1, -1} };
/* 0x022067CC */
const s16 sQuest67KeyItems[2] = { 369, -1 };
/* 0x02206A70 */
const WayBlockChange sQuest68WayBlocks[3] = { {3818, 1}, {3868, 0}, {-1, -1} };
/* 0x02206B34 */
const WayBlockChange sQuest69WayBlocks[4] = { {3716, 1}, {3718, 1}, {3720, 1}, {-1, -1} };
/* 0x022067D4 */
const s16 sQuest69KeyItems[2] = { 370, -1 };
/* 0x02206C70 */
const WayBlockChange sQuest70WayBlocks[5] = { {3733, 1}, {3734, 1}, {3735, 1}, {3736, 1}, {-1, -1} };
/* 0x022067D8 */
const s16 sQuest70KeyItems[2] = { 371, -1 };
/* 0x02206A4C */
const WayBlockChange sQuest71WayBlocks[3] = { {3721, 1}, {3851, 0}, {-1, -1} };
/* 0x02206866 */
const s16 sQuest71KeyItems[3] = { 372, 373, -1 };
/* 0x02206B64 */
const WayBlockChange sQuest72WayBlocks[4] = { {3840, 1}, {3768, 1}, {3766, 1}, {-1, -1} };
/* 0x022067DC */
const s16 sQuest72KeyItems[2] = { 374, -1 };
/* 0x02206B84 */
const WayBlockChange sQuest73WayBlocks[4] = { {3790, 1}, {3788, 1}, {3860, 0}, {-1, -1} };
/* 0x02206948 */
const s16 sQuest73KeyItems[4] = { 375, 376, 377, -1 };
/* 0x02206A94 */
const WayBlockChange sQuest74WayBlocks[3] = { {3793, 1}, {3861, 0}, {-1, -1} };
/* 0x0220689C */
const s16 sQuest74KeyItems[3] = { 378, 379, -1 };
/* 0x02206BE4 */
const WayBlockChange sQuest75WayBlocks[4] = { {3800, 1}, {3806, 1}, {3783, 1}, {-1, -1} };
/* 0x02206968 */
const s16 sQuest75KeyItems[4] = { 380, 381, 382, -1 };
/* 0x02206BF4 */
const WayBlockChange sQuest76WayBlocks[4] = { {3769, 1}, {3840, 1}, {3770, 1}, {-1, -1} };
/* 0x0220684E */
const s16 sQuest76KeyItems[3] = { 383, 384, -1 };
/* 0x02206998 */
const WayBlockChange sQuest77WayBlocks[2] = { {3867, 0}, {-1, -1} };
/* 0x022068B0 */
const s16 sQuest77KeyItems[4] = { 385, 386, 387, -1 };
/* 0x02206804 */
const s16 sQuest78KeyItems[2] = { 388, -1 };
/* 0x02206B74 */
const WayBlockChange sQuest79WayBlocks[4] = { {3715, 1}, {3849, 0}, {3850, 0}, {-1, -1} };
/* 0x02206910 */
const WayBlockChange sQuest80WayBlocks[2] = { {3746, 1}, {-1, -1} };
/* 0x022067C4 */
const s16 sQuest80KeyItems[2] = { 389, -1 };
/* 0x02206B14 */
const WayBlockChange sQuest81WayBlocks[4] = { {3753, 1}, {3854, 0}, {3842, 1}, {-1, -1} };
/* 0x022067F4 */
const s16 sQuest81KeyItems[2] = { 390, -1 };
/* 0x02206C5C */
const WayBlockChange sQuest82WayBlocks[5] = { {3758, 1}, {3855, 0}, {3878, 1}, {3874, 1}, {-1, -1} };
/* 0x02206B44 */
const WayBlockChange sQuest83WayBlocks[4] = { {3854, 0}, {3753, 1}, {3842, 1}, {-1, -1} };
/* 0x0220685A */
const s16 sQuest83KeyItems[3] = { 356, 357, -1 };
/* 0x02206A64 */
const WayBlockChange sQuest84WayBlocks[3] = { {3774, 1}, {3775, 1}, {-1, -1} };
/* 0x02206CAC */
const WayBlockChange sQuest85WayBlocks[5] = { {3759, 1}, {3855, 0}, {3878, 1}, {3874, 1}, {-1, -1} };
/* 0x02206814 */
const s16 sQuest85KeyItems[2] = { 393, -1 };
/* 0x02207044 */
const WayBlockChange sQuest86WayBlocks[7] = { {3818, 1}, {3825, 1}, {3823, 1}, {3826, 1}, {3827, 1}, {3868, 0}, {-1, -1} };
/* 0x02206818 */
const s16 sQuest86KeyItems[3] = { 394, 395, -1 };
/* 0x022069A8 */
const WayBlockChange sQuest87WayBlocks[2] = { {3709, 1}, {-1, -1} };
/* 0x02206854 */
const s16 sQuest87KeyItems[3] = { 396, 397, -1 };
/* 0x02206BB4 */
const WayBlockChange sQuest88WayBlocks[4] = { {3738, 1}, {3739, 1}, {3740, 1}, {-1, -1} };
/* 0x022067A4 */
const s16 sQuest88KeyItems[2] = { 398, -1 };
/* 0x022069F8 */
const WayBlockChange sQuest89WayBlocks[3] = { {3738, 1}, {3743, 1}, {-1, -1} };
/* 0x02206908 */
const s16 sQuest89KeyItems[4] = { 399, 400, 401, -1 };
/* 0x02206B94 */
const WayBlockChange sQuest90WayBlocks[4] = { {3836, 1}, {3878, 1}, {3874, 1}, {-1, -1} };
/* 0x02206878 */
const s16 sQuest90KeyItems[3] = { 402, 403, -1 };
/* 0x02206CE8 */
const WayBlockChange sQuest91WayBlocks[5] = { {3771, 1}, {3774, 1}, {3775, 1}, {3838, 1}, {-1, -1} };
/* 0x022067E4 */
const s16 sQuest91KeyItems[2] = { 404, -1 };
/* 0x02206A10 */
const WayBlockChange sQuest92WayBlocks[3] = { {3837, 1}, {3775, 1}, {-1, -1} };
/* 0x02206A34 */
const WayBlockChange sQuest93WayBlocks[3] = { {3791, 1}, {3793, 1}, {-1, -1} };
/* 0x022067E8 */
const s16 sQuest93KeyItems[2] = { 406, -1 };
/* 0x0220688A */
const s16 sQuest94KeyItems[3] = { 407, 408, -1 };
/* 0x02206ADC */
const WayBlockChange sQuest95WayBlocks[3] = { {3817, 1}, {3867, 0}, {-1, -1} };

/* 0x0220798C the quest records by number (Quest_Get), one quest a line. The columns:
 * map, area, destination, difficulty, kind, oneEnemyChance, maxEnemies, stepCount, unusedA,
 * steps, wayBlocks, clearFlags, keyItems,
 * rewardMoney, rewardItem, unused22, rewardPoints,
 * flagAccepted, flagStep1, flagStep2, flagStep3, flagDone,
 * client, ownedKind, ownedCount, neededLevel, neededDone, pad39, neededFlagA, neededFlagB, neededLink, personalities, unused42 */
const Quest gQuests[QUEST_COUNT] = {
    { 248, 3, 7, 1, 0, 100, 1, 7, 0, sQuest0Steps, 0, 0, sQuest0KeyItems, 0, 65535, 0, 0, 3380, 101, 117, 1462, 126, 782, 9999, 0, 0, 0, 0, -1, -1, 0, 255, 0 },
    { 314, 4, 7, 1, 0, 40, 2, 3, 0, sQuest1Steps, sQuest1WayBlocks, 0, 0, 0, 65535, 0, 0, 3381, 141, 145, 1462, 149, 782, 9999, 0, 0, 1, 0, 111, -1, 0, 255, 0 },
    { 339, 0, 9, 2, 0, 20, 3, 4, 0, sQuest2Steps, sQuest2WayBlocks, 0, 0, 7180, 289, 0, 110, 160, 163, 166, 170, 171, 782, 9999, 0, 0, 4, 0, 149, -1, 0, 255, 0 },
    { 358, 0, 13, 2, 0, 15, 3, 4, 0, sQuest3Steps, sQuest3WayBlocks, 0, sQuest3KeyItems, 7185, 143, 0, 115, 182, 183, 185, 190, 191, 782, 9999, 0, 0, 7, 0, 171, -1, 0, 255, 0 },
    { 331, 0, 10, 3, 0, 20, 4, 4, 0, sQuest4Steps, sQuest4WayBlocks, 0, 0, 10580, 34, 0, 160, 202, 203, 209, 210, 211, 782, 9999, 0, 0, 10, 0, 191, -1, 0, 255, 0 },
    { 367, 0, 12, 3, 0, 15, 4, 4, 0, sQuest5Steps, sQuest5WayBlocks, 0, sQuest5KeyItems, 10585, 145, 0, 165, 222, 223, 223, 230, 231, 782, 9999, 0, 0, 13, 0, 211, -1, 0, 255, 0 },
    { 497, 4, 6, 4, 0, 10, 4, 4, 0, sQuest6Steps, sQuest6WayBlocks, 0, sQuest6KeyItems, 13590, 183, 0, 190, 242, 243, 246, 250, 251, 783, 9999, 0, 0, 16, 0, 231, -1, 0, 255, 0 },
    { 399, 0, 17, 4, 0, 20, 3, 5, 0, sQuest7Steps, sQuest7WayBlocks, 0, sQuest7KeyItems, 13180, 146, 0, 150, 262, 263, 269, 270, 271, 783, 9999, 0, 0, 19, 0, 251, -1, 0, 255, 0 },
    { 418, 0, 15, 5, 0, 15, 4, 4, 0, sQuest8Steps, sQuest8WayBlocks, 0, 0, 16585, 184, 0, 205, 282, 283, 287, 290, 291, 782, 9999, 0, 0, 22, 0, 271, -1, 0, 255, 0 },
    { 454, 3, -1, 6, 0, 15, 3, 7, 0, sQuest9Steps, sQuest9WayBlocks, 0, sQuest9KeyItems, 37185, 147, 0, 195, 302, 303, 1462, 310, 311, 782, 9999, 0, 0, 25, 0, 291, -1, 0, 255, 0 },
    { 468, 4, 20, 6, 0, 20, 3, 4, 0, sQuest10Steps, sQuest10WayBlocks, 0, 0, 50380, 158, 0, 190, 322, 323, 324, 330, 331, 782, 9999, 0, 0, 28, 0, 311, -1, 0, 255, 0 },
    { 283, 3, 2, 6, 0, 0, 5, 4, 0, sQuest11Steps, 0, 0, 0, 64000, 74, 0, 270, 342, 343, 1462, 350, 351, 782, 9999, 0, 0, 29, 0, 331, 3227, 1, 255, 0 },
    { 270, 3, 6, 1, 5, 100, 1, 8, 0, sQuest12Steps, 0, 0, sQuest12KeyItems, 0, 65535, 0, 0, 3382, 383, 389, 390, 391, 812, 9999, 0, 0, 0, 0, -1, -1, 0, 255, 0 },
    { 323, 0, 4, 1, 5, 40, 2, 3, 0, sQuest13Steps, sQuest13WayBlocks, 0, 0, 0, 65535, 0, 0, 3383, 423, 429, 430, 431, 812, 9999, 0, 0, 1, 0, 391, -1, 0, 255, 0 },
    { 339, 0, 9, 2, 5, 20, 3, 4, 0, sQuest14Steps, sQuest14WayBlocks, 0, 0, 7180, 289, 0, 110, 442, 445, 451, 452, 453, 812, 9999, 0, 0, 4, 0, 431, -1, 0, 255, 0 },
    { 358, 0, 13, 2, 5, 15, 3, 4, 0, sQuest15Steps, sQuest15WayBlocks, 0, sQuest15KeyItems, 7185, 143, 0, 115, 462, 463, 469, 470, 471, 812, 9999, 0, 0, 7, 0, 453, -1, 0, 255, 0 },
    { 333, 0, 10, 3, 5, 20, 4, 4, 0, sQuest16Steps, sQuest16WayBlocks, 0, 0, 10580, 34, 0, 160, 482, 483, 489, 490, 491, 812, 9999, 0, 0, 10, 0, 471, -1, 0, 255, 0 },
    { 367, 0, 12, 3, 5, 15, 4, 4, 0, sQuest17Steps, sQuest17WayBlocks, 0, sQuest17KeyItems, 10585, 145, 0, 165, 502, 503, 509, 510, 511, 812, 9999, 0, 0, 13, 0, 491, -1, 0, 255, 0 },
    { 493, 1, 6, 4, 5, 10, 4, 4, 0, sQuest18Steps, sQuest18WayBlocks, 0, sQuest18KeyItems, 13590, 183, 0, 190, 522, 523, 529, 530, 531, 813, 9999, 0, 0, 16, 0, 511, -1, 0, 255, 0 },
    { 403, 0, 17, 4, 5, 20, 3, 5, 0, sQuest19Steps, sQuest19WayBlocks, 0, 0, 13180, 146, 0, 150, 542, 543, 549, 550, 551, 813, 9999, 0, 0, 19, 0, 531, -1, 0, 255, 0 },
    { 418, 0, 15, 5, 5, 15, 4, 4, 0, sQuest20Steps, sQuest20WayBlocks, 0, 0, 16585, 184, 0, 205, 562, 563, 569, 570, 571, 812, 9999, 0, 0, 22, 0, 551, -1, 0, 255, 0 },
    { 462, 2, -1, 6, 5, 15, 3, 7, 0, sQuest21Steps, sQuest21WayBlocks, 0, sQuest21KeyItems, 37185, 147, 0, 195, 582, 583, 1462, 590, 591, 812, 9999, 0, 0, 25, 0, 571, -1, 0, 255, 0 },
    { 468, 4, 20, 6, 5, 20, 3, 4, 0, sQuest22Steps, sQuest22WayBlocks, 0, 0, 50380, 166, 0, 190, 602, 603, 609, 610, 611, 812, 9999, 0, 0, 28, 0, 591, -1, 0, 255, 0 },
    { 283, 3, 2, 6, 5, 0, 5, 4, 0, sQuest23Steps, 0, 0, 0, 64000, 74, 0, 270, 622, 623, 1462, 630, 631, 812, 9999, 0, 0, 29, 0, 611, 3227, 1, 255, 0 },
    { 485, 0, 6, 1, 1, 20, 2, 4, 0, sQuest24Steps, sQuest24WayBlocks, 0, 0, 3280, 143, 0, 60, 662, 663, 669, 670, 671, 869, 9999, 0, 0, 2, 0, 149, -1, 0, 255, 0 },
    { 318, 0, 7, 2, 1, 15, 4, 4, 0, sQuest25Steps, sQuest25WayBlocks, 0, 0, 6585, 241, 0, 145, 672, 673, 679, 680, 681, 870, 9999, 0, 0, 5, 0, 171, -1, 0, 255, 0 },
    { 485, 0, 6, 2, 1, 10, 4, 6, 0, sQuest26Steps, sQuest26WayBlocks, 0, sQuest26KeyItems, 7790, 149, 0, 150, 682, 683, 689, 690, 691, 111, 9999, 0, 0, 8, 0, 191, -1, 0, 1, 0 },
    { 331, 0, 10, 2, 1, 20, 4, 5, 0, sQuest27Steps, sQuest27WayBlocks, 0, sQuest27KeyItems, 6580, 128, 0, 140, 692, 693, 699, 700, 701, 871, 9999, 0, 0, 11, 0, 211, -1, 0, 255, 0 },
    { 367, 0, 12, 3, 1, 15, 4, 7, 0, sQuest28Steps, sQuest28WayBlocks, 0, sQuest28KeyItems, 10785, 157, 0, 165, 702, 703, 709, 710, 711, 210, 9999, 0, 0, 14, 0, 231, -1, 0, 1, 0 },
    { 497, 4, 6, 4, 1, 10, 3, 5, 0, sQuest29Steps, sQuest29WayBlocks, 0, 0, 11190, 130, 0, 160, 712, 713, 719, 720, 721, 872, 9999, 0, 0, 17, 0, 251, -1, 0, 255, 0 },
    { 399, 0, 17, 4, 1, 15, 5, 6, 0, sQuest30Steps, sQuest30WayBlocks, 0, sQuest30KeyItems, 14235, 240, 0, 215, 722, 723, 729, 730, 731, 290, 9999, 0, 0, 20, 0, 271, -1, 0, 1, 0 },
    { 333, 0, 10, 5, 1, 15, 5, 8, 0, sQuest31Steps, sQuest31WayBlocks, 0, sQuest31KeyItems, 14485, 264, 0, 235, 732, 733, 739, 740, 741, 873, 9999, 0, 0, 23, 0, 291, -1, 0, 255, 0 },
    { 436, 6, 16, 6, 1, 10, 3, 4, 0, sQuest32Steps, sQuest32WayBlocks, 0, 0, 16190, 32, 0, 200, 742, 743, 749, 750, 751, 874, 9999, 0, 0, 26, 0, 311, -1, 0, 255, 0 },
    { 307, 4, 3, 1, 2, 20, 2, 4, 0, sQuest33Steps, 0, 0, sQuest33KeyItems, 3280, 177, 0, 60, 762, 763, 769, 770, 771, 875, 9999, 0, 0, 2, 0, 149, -1, 0, 255, 0 },
    { 341, 0, 9, 1, 2, 15, 4, 5, 0, sQuest34Steps, sQuest34WayBlocks, 0, sQuest34KeyItems, 4785, 243, 0, 125, 772, 773, 779, 780, 781, 272, 9999, 0, 0, 5, 0, 171, -1, 0, 16, 0 },
    { 360, 0, 13, 2, 2, 15, 4, 6, 0, sQuest35Steps, sQuest35WayBlocks, 0, sQuest35KeyItems, 6585, 153, 0, 145, 782, 783, 789, 790, 791, 876, 9999, 0, 0, 8, 0, 191, -1, 0, 255, 0 },
    { 381, 0, 11, 2, 2, 15, 4, 5, 0, sQuest36Steps, sQuest36WayBlocks, 0, 0, 7785, 97, 0, 145, 792, 793, 799, 800, 801, 197, 9999, 0, 0, 11, 0, 211, -1, 0, 4, 0 },
    { 412, 6, 18, 3, 2, 20, 3, 6, 0, sQuest37Steps, 0, 0, sQuest37KeyItems, 8680, 276, 0, 130, 802, 803, 809, 810, 811, 877, 9999, 0, 0, 14, 0, 231, -1, 0, 255, 0 },
    { 495, 0, 6, 3, 2, 10, 5, 8, 0, sQuest38Steps, sQuest38WayBlocks, 0, sQuest38KeyItems, 11240, 163, 0, 200, 812, 813, 819, 820, 821, 289, 9999, 0, 0, 17, 0, 251, -1, 0, 32, 0 },
    { 376, 0, 12, 4, 2, 15, 5, 6, 0, sQuest39Steps, sQuest39WayBlocks, 0, 0, 11985, 260, 0, 215, 822, 823, 829, 830, 831, 878, 9999, 0, 0, 20, 0, 271, -1, 0, 255, 0 },
    { 384, 0, 11, 5, 2, 15, 4, 6, 0, sQuest40Steps, sQuest40WayBlocks, 0, sQuest40KeyItems, 16785, 2, 0, 205, 832, 833, 839, 840, 841, 204, 9999, 0, 0, 23, 0, 291, -1, 0, 16, 0 },
    { 447, 0, 19, 6, 2, 10, 3, 7, 0, sQuest41Steps, sQuest41WayBlocks, 0, sQuest41KeyItems, 19340, 265, 0, 200, 842, 843, 849, 850, 851, 475, 9999, 0, 0, 26, 0, 311, -1, 0, 1, 0 },
    { 314, 4, 7, 1, 3, 20, 4, 5, 0, sQuest42Steps, sQuest42WayBlocks, 0, sQuest42KeyItems, 4080, 180, 0, 120, 862, 863, 869, 870, 871, 879, 9999, 0, 0, 2, 0, 149, -1, 0, 255, 0 },
    { 306, 0, 3, 2, 3, 15, 4, 4, 0, sQuest43Steps, 0, 0, sQuest43KeyItems, 6585, 249, 0, 145, 872, 873, 879, 880, 881, 880, 9999, 0, 0, 5, 0, 171, -1, 0, 255, 0 },
    { 344, 0, 9, 2, 3, 20, 4, 8, 0, sQuest44Steps, sQuest44WayBlocks, 0, sQuest44KeyItems, 7780, 151, 0, 140, 882, 883, 889, 890, 891, 230, 9999, 0, 0, 8, 0, 191, -1, 0, 8, 0 },
    { 383, 0, 11, 2, 3, 20, 3, 6, 0, sQuest45Steps, sQuest45WayBlocks, 0, sQuest45KeyItems, 6180, 275, 0, 110, 892, 893, 899, 900, 901, 881, 9999, 0, 0, 11, 0, 211, -1, 0, 255, 0 },
    { 335, 16, 10, 3, 3, 20, 4, 5, 0, sQuest46Steps, sQuest46WayBlocks, 0, 0, 10780, 129, 0, 160, 902, 903, 909, 910, 911, 249, 9999, 0, 0, 14, 0, 231, -1, 0, 1, 0 },
    { 373, 0, 12, 3, 3, 15, 5, 4, 0, sQuest47Steps, sQuest47WayBlocks, 0, sQuest47KeyItems, 11235, 161, 0, 195, 912, 913, 919, 920, 921, 882, 9999, 0, 0, 17, 0, 251, -1, 0, 255, 0 },
    { 493, 1, 6, 4, 3, 10, 5, 5, 0, sQuest48Steps, sQuest48WayBlocks, 0, sQuest48KeyItems, 14240, 262, 0, 220, 922, 923, 929, 930, 931, 331, 9999, 0, 0, 20, 0, 271, -1, 0, 16, 0 },
    { 422, 2, 15, 5, 3, 20, 3, 7, 0, sQuest49Steps, sQuest49WayBlocks, 0, sQuest49KeyItems, 13680, 267, 0, 170, 932, 933, 939, 940, 941, 883, 9999, 0, 0, 23, 0, 291, -1, 0, 255, 0 },
    { 436, 6, 16, 6, 3, 10, 3, 4, 0, sQuest50Steps, sQuest50WayBlocks, 0, sQuest50KeyItems, 16190, 5, 0, 200, 942, 943, 949, 950, 951, 884, 9999, 0, 0, 26, 0, 311, -1, 0, 255, 0 },
    { 323, 0, 4, 1, 4, 15, 3, 4, 0, sQuest51Steps, sQuest51WayBlocks, 0, sQuest51KeyItems, 3685, 235, 0, 95, 962, 963, 969, 970, 971, 885, 9999, 0, 0, 2, 0, 149, -1, 0, 255, 0 },
    { 487, 6, 6, 1, 4, 20, 4, 5, 0, sQuest52Steps, sQuest52WayBlocks, 0, sQuest52KeyItems, 4780, 132, 0, 120, 972, 973, 979, 980, 981, 239, 9999, 0, 0, 5, 0, 171, -1, 0, 32, 0 },
    { 323, 0, 4, 2, 4, 10, 3, 6, 0, sQuest53Steps, sQuest53WayBlocks, 0, sQuest53KeyItems, 6190, 154, 0, 120, 982, 983, 989, 990, 991, 886, 9999, 0, 0, 8, 0, 191, -1, 0, 255, 0 },
    { 364, 0, 13, 2, 4, 15, 5, 5, 0, sQuest54Steps, sQuest54WayBlocks, 0, sQuest54KeyItems, 8235, 272, 0, 175, 992, 993, 999, 1000, 1001, 110, 9999, 0, 0, 11, 0, 211, -1, 0, 4, 0 },
    { 411, 0, 18, 3, 4, 20, 3, 7, 0, sQuest55Steps, 0, 0, sQuest55KeyItems, 8680, 219, 0, 130, 1002, 1003, 1009, 1010, 1011, 887, 9999, 0, 0, 14, 0, 231, -1, 0, 255, 0 },
    { 365, 0, 13, 3, 4, 20, 5, 6, 0, sQuest56Steps, sQuest56WayBlocks, 0, sQuest56KeyItems, 11230, 276, 0, 190, 1012, 1013, 1019, 1020, 1021, 228, 9999, 0, 0, 17, 0, 251, -1, 0, 16, 0 },
    { 406, 0, 17, 4, 4, 10, 3, 8, 0, sQuest57Steps, sQuest57WayBlocks, 0, sQuest57KeyItems, 11190, 237, 0, 160, 1022, 1023, 1029, 1030, 1031, 888, 9999, 0, 0, 20, 0, 271, -1, 0, 255, 0 },
    { 426, 10, 15, 5, 4, 20, 5, 4, 0, sQuest58Steps, 0, 0, sQuest58KeyItems, 17230, 74, 0, 230, 1032, 1033, 1039, 1040, 1041, 301, 9999, 0, 0, 23, 0, 291, -1, 0, 1, 0 },
    { 452, 0, 19, 6, 4, 10, 5, 8, 0, sQuest59Steps, sQuest59WayBlocks, 0, 0, 20240, 266, 0, 260, 1042, 1043, 1049, 1050, 1051, 465, 9999, 0, 0, 26, 0, 311, -1, 0, 16, 0 },
    { 485, 0, 6, 1, 6, 20, 2, 4, 0, sQuest60Steps, sQuest60WayBlocks, 0, 0, 3280, 235, 0, 60, 1062, 1063, 1069, 1070, 1071, 889, 9999, 0, 0, 2, 0, 431, -1, 0, 255, 0 },
    { 306, 0, 3, 2, 6, 10, 4, 4, 0, sQuest61Steps, 0, 0, sQuest61KeyItems, 6590, 241, 0, 150, 1072, 1073, 1079, 1080, 1081, 890, 9999, 0, 0, 5, 0, 453, -1, 0, 255, 0 },
    { 490, 0, 6, 2, 6, 10, 4, 6, 0, sQuest62Steps, sQuest62WayBlocks, 0, sQuest62KeyItems, 7790, 152, 0, 150, 1082, 1083, 1089, 1090, 1091, 141, 9999, 0, 0, 8, 0, 471, -1, 0, 1, 0 },
    { 347, 0, 8, 2, 6, 15, 4, 5, 0, sQuest63Steps, sQuest63WayBlocks, 0, 0, 6585, 128, 0, 145, 1092, 1093, 1099, 1100, 1101, 891, 9999, 0, 0, 11, 0, 491, -1, 0, 255, 0 },
    { 394, 6, 14, 3, 6, 20, 3, 6, 0, sQuest64Steps, sQuest64WayBlocks, 0, sQuest64KeyItems, 10330, 276, 0, 130, 1102, 1103, 1109, 1110, 1111, 215, 9999, 0, 0, 14, 0, 511, -1, 0, 4, 0 },
    { 493, 1, 6, 4, 6, 10, 3, 5, 0, sQuest65Steps, sQuest65WayBlocks, 0, 0, 11190, 165, 0, 160, 1112, 1113, 1119, 1120, 1121, 892, 9999, 0, 0, 17, 0, 531, -1, 0, 255, 0 },
    { 406, 0, 17, 4, 6, 15, 5, 6, 0, sQuest66Steps, sQuest66WayBlocks, 0, sQuest66KeyItems, 14235, 260, 0, 215, 1122, 1123, 1129, 1130, 1131, 370, 9999, 0, 0, 20, 0, 551, -1, 0, 8, 0 },
    { 422, 2, 15, 5, 6, 15, 3, 7, 0, sQuest67Steps, sQuest67WayBlocks, 0, sQuest67KeyItems, 13685, 268, 0, 175, 1132, 1133, 1139, 1140, 1141, 893, 9999, 0, 0, 23, 0, 571, -1, 0, 255, 0 },
    { 452, 0, 19, 6, 6, 10, 3, 8, 0, sQuest68Steps, sQuest68WayBlocks, 0, 0, 16190, 2, 0, 200, 1142, 1143, 1149, 1150, 1151, 894, 9999, 0, 0, 26, 0, 591, -1, 0, 255, 0 },
    { 323, 0, 4, 1, 8, 15, 3, 4, 0, sQuest69Steps, sQuest69WayBlocks, 0, sQuest69KeyItems, 3685, 180, 0, 95, 1162, 1163, 1169, 1170, 1171, 895, 9999, 0, 0, 2, 0, 431, -1, 0, 255, 0 },
    { 487, 6, 6, 1, 8, 10, 4, 5, 0, sQuest70Steps, sQuest70WayBlocks, 0, sQuest70KeyItems, 4790, 132, 0, 130, 1172, 1173, 1179, 1180, 1181, 191, 9999, 0, 0, 5, 0, 453, -1, 0, 1, 0 },
    { 326, 0, 4, 2, 8, 20, 4, 6, 0, sQuest71Steps, sQuest71WayBlocks, 0, sQuest71KeyItems, 6580, 156, 0, 140, 1182, 1183, 1189, 1190, 1191, 896, 9999, 0, 0, 8, 0, 471, -1, 0, 255, 0 },
    { 355, 12, 8, 2, 8, 20, 4, 6, 0, sQuest72Steps, sQuest72WayBlocks, 0, sQuest72KeyItems, 7780, 97, 0, 140, 1192, 1193, 1199, 1200, 1201, 293, 9999, 0, 0, 11, 0, 491, -1, 0, 16, 0 },
    { 394, 6, 14, 3, 8, 20, 3, 7, 0, sQuest73Steps, sQuest73WayBlocks, 0, sQuest73KeyItems, 8680, 171, 0, 130, 1202, 1203, 1209, 1210, 1211, 897, 9999, 0, 0, 14, 0, 511, -1, 0, 255, 0 },
    { 495, 0, 6, 3, 8, 10, 5, 8, 0, sQuest74Steps, sQuest74WayBlocks, 0, sQuest74KeyItems, 11240, 130, 0, 200, 1212, 1213, 1219, 1220, 1221, 345, 9999, 0, 0, 17, 0, 531, -1, 0, 4, 0 },
    { 406, 0, 17, 4, 8, 10, 3, 8, 0, sQuest75Steps, sQuest75WayBlocks, 0, sQuest75KeyItems, 11190, 262, 0, 160, 1222, 1223, 1229, 1230, 1231, 898, 9999, 0, 0, 20, 0, 551, -1, 0, 255, 0 },
    { 352, 0, 8, 5, 8, 15, 5, 6, 0, sQuest76Steps, sQuest76WayBlocks, 0, sQuest76KeyItems, 17235, 32, 0, 235, 1232, 1233, 1239, 1240, 1241, 439, 9999, 0, 0, 23, 0, 571, -1, 0, 128, 0 },
    { 432, 8, 16, 6, 8, 10, 5, 4, 0, sQuest77Steps, sQuest77WayBlocks, 0, sQuest77KeyItems, 20240, 271, 0, 260, 1242, 1243, 1249, 1250, 1251, 482, 9999, 0, 0, 26, 0, 591, -1, 0, 16, 0 },
    { 307, 4, 3, 1, 9, 20, 2, 4, 0, sQuest78Steps, 0, 0, sQuest78KeyItems, 3280, 177, 0, 60, 1262, 1263, 1269, 1270, 1271, 899, 9999, 0, 0, 2, 0, 431, -1, 0, 255, 0 },
    { 314, 4, 7, 2, 9, 15, 4, 4, 0, sQuest79Steps, sQuest79WayBlocks, 0, 0, 6585, 249, 0, 145, 1272, 1273, 1279, 1280, 1281, 900, 9999, 0, 0, 5, 0, 453, -1, 0, 255, 0 },
    { 360, 0, 13, 2, 9, 20, 4, 6, 0, sQuest80Steps, sQuest80WayBlocks, 0, sQuest80KeyItems, 7780, 155, 0, 140, 1282, 1283, 1289, 1290, 1291, 136, 9999, 0, 0, 8, 0, 471, -1, 0, 128, 0 },
    { 364, 0, 13, 2, 9, 15, 4, 5, 0, sQuest81Steps, sQuest81WayBlocks, 0, sQuest81KeyItems, 6585, 275, 0, 145, 1292, 1293, 1299, 1300, 1301, 901, 9999, 0, 0, 11, 0, 491, -1, 0, 255, 0 },
    { 335, 16, 10, 3, 9, 10, 4, 5, 0, sQuest82Steps, sQuest82WayBlocks, 0, 0, 10790, 169, 0, 170, 1302, 1303, 1309, 1310, 1311, 250, 9999, 0, 0, 14, 0, 511, -1, 0, 16, 0 },
    { 365, 0, 13, 3, 9, 15, 5, 6, 0, sQuest83Steps, sQuest83WayBlocks, 0, sQuest83KeyItems, 9485, 276, 0, 195, 1312, 1313, 1319, 1320, 1321, 902, 9999, 0, 0, 17, 0, 531, -1, 0, 255, 0 },
    { 376, 0, 12, 4, 9, 10, 5, 6, 0, sQuest84Steps, sQuest84WayBlocks, 0, 0, 14240, 237, 0, 220, 1322, 1323, 1329, 1330, 1331, 300, 9999, 0, 0, 20, 0, 551, -1, 0, 1, 0 },
    { 333, 0, 10, 5, 9, 20, 5, 8, 0, sQuest85Steps, sQuest85WayBlocks, 0, sQuest85KeyItems, 14480, 269, 0, 230, 1332, 1333, 1339, 1340, 1341, 903, 9999, 0, 0, 23, 0, 571, -1, 0, 255, 0 },
    { 447, 0, 19, 6, 9, 10, 3, 7, 0, sQuest86Steps, sQuest86WayBlocks, 0, sQuest86KeyItems, 16190, 5, 0, 200, 1342, 1343, 1349, 1350, 1351, 904, 9999, 0, 0, 26, 0, 591, -1, 0, 255, 0 },
    { 314, 4, 7, 1, 7, 20, 3, 5, 0, sQuest87Steps, sQuest87WayBlocks, 0, sQuest87KeyItems, 3680, 143, 0, 90, 1362, 1363, 1369, 1370, 1371, 905, 9999, 0, 0, 2, 0, 431, -1, 0, 255, 0 },
    { 341, 0, 9, 1, 7, 15, 4, 5, 0, sQuest88Steps, sQuest88WayBlocks, 0, sQuest88KeyItems, 4785, 243, 0, 125, 1372, 1373, 1379, 1380, 1381, 179, 9999, 0, 0, 5, 0, 453, -1, 0, 8, 0 },
    { 344, 0, 9, 2, 7, 15, 5, 8, 0, sQuest89Steps, sQuest89WayBlocks, 0, sQuest89KeyItems, 6985, 150, 0, 175, 1382, 1383, 1389, 1390, 1391, 906, 9999, 0, 0, 8, 0, 471, -1, 0, 255, 0 },
    { 333, 0, 10, 2, 7, 10, 4, 5, 0, sQuest90Steps, sQuest90WayBlocks, 0, sQuest90KeyItems, 7790, 272, 0, 150, 1392, 1393, 1399, 1400, 1401, 206, 9999, 0, 0, 11, 0, 491, -1, 0, 8, 0 },
    { 367, 0, 12, 3, 7, 15, 4, 7, 0, sQuest91Steps, sQuest91WayBlocks, 0, sQuest91KeyItems, 9085, 129, 0, 165, 1402, 1403, 1409, 1410, 1411, 907, 9999, 0, 0, 14, 0, 511, -1, 0, 255, 0 },
    { 373, 0, 12, 3, 7, 15, 5, 4, 0, sQuest92Steps, sQuest92WayBlocks, 0, 0, 11235, 159, 0, 195, 1412, 1413, 1419, 1420, 1421, 183, 9999, 0, 0, 17, 0, 531, -1, 0, 1, 0 },
    { 493, 1, 6, 4, 7, 10, 3, 5, 0, sQuest93Steps, sQuest93WayBlocks, 0, sQuest93KeyItems, 11190, 240, 0, 160, 1422, 1423, 1429, 1430, 1431, 908, 9999, 0, 0, 20, 0, 551, -1, 0, 255, 0 },
    { 426, 10, 15, 5, 7, 15, 5, 4, 0, sQuest94Steps, 0, 0, sQuest94KeyItems, 17235, 74, 0, 235, 1432, 1433, 1439, 1440, 1441, 298, 9999, 0, 0, 23, 0, 571, -1, 0, 1, 0 },
    { 436, 6, 16, 6, 7, 10, 5, 4, 0, sQuest95Steps, sQuest95WayBlocks, 0, 0, 20240, 270, 0, 260, 1442, 1443, 1449, 1450, 1451, 428, 9999, 0, 0, 26, 0, 591, -1, 0, 16, 0 },
};
