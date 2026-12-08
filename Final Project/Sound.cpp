//#include <iostream>
//#include "DebugCallback.h"
//#include "Namespaces.h"
//#include "Sound.h"
//
//using namespace std;
//
//void sound()
//{
//    int currSound = 0;
//    int lastSound = 0;
//
//    if (scene::mode != -1)
//    {
//        PlaySound(scene::bg_sound, NULL, SND_FILENAME | SND_ASYNC);
//        cout << scene::mode << endl;
//    }
//
//    switch (scene::mode)
//    {
//    case 1:
//        currSound = 1;
//        if (lastSound != currSound)
//        {
//            PlaySound(scene::chrom_sound, NULL, SND_FILENAME | SND_ASYNC);
//            cout << scene::mode << endl;
//            break;
//        }
//    case 2:
//        currSound = 2;
//        if (lastSound != currSound)
//        {
//            PlaySound(scene::bloom_sound, NULL, SND_FILENAME | SND_ASYNC);
//            cout << scene::mode << endl;
//            break;
//        }
//    case 3:
//        currSound = 3;
//        if (lastSound != currSound)
//        {
//            PlaySound(scene::noise_sound, NULL, SND_FILENAME | SND_ASYNC);
//            cout << scene::mode << endl;
//            break;
//        }
//    case 4:
//        if (lastSound != currSound)
//        {
//            currSound = 4;
//            PlaySound(scene::depth_sound, NULL, SND_FILENAME | SND_ASYNC);
//            cout << scene::mode << endl;
//            break;
//        }
//    }
//
//    lastSound = currSound;
//}