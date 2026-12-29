

struct Voice {
  char *decoded;
  char *playing;
  char unusedBytes1[12];
  char *path;             // [0x80]
  char unusedBytes2[4];
  u16 rate;
  u8 frames;
  short chunk;
  int ended;
  int section;
  int got;
  bool opened;
};
#define APP(s) appendText_ool(v->path, 0x80, s)
#define chdir_(d) nitroFSInit((char *)(d))
// reads a word aloud: finds its Ogg file and plays it
void playWord(Voice *v, char *w)
{
  v->path[0] = 0;
  if (w[1] == 0) w[2] = 0;
  for (short i = 0; (size_t)i < strlen(w); i++) w[i] = tolower(w[i]);
  if (w[0] > 0x7f) {
    v->rate = 8000; v->frames = 4; v->chunk = 0x1000;
    v->path[0] = 0;
    APP("nitro:/edicpop/sound/");
    if (w[0] <= 0xa1) {
      chdir_("/edicpop/sound/LexThaiOGG_1"); APP("\241/");
    }
    else if (w[0] <= 0xa4) {
      chdir_("/edicpop/sound/LexThaiOGG_2"); APP("\242_\244/");
    }
    else if (w[0] <= 0xad) {
      chdir_("/edicpop/sound/LexThaiOGG_3"); APP("\245_\255/");
    }
    else if (w[0] <= 0xb5) {
      chdir_("/edicpop/sound/LexThaiOGG_4"); APP("\256_\265/");
    }
    else if (w[0] <= 0xb9) {
      chdir_("/edicpop/sound/LexThaiOGG_5"); APP("\266_\271/");
    }
    else if (w[0] <= 0xbc) {
      chdir_("/edicpop/sound/LexThaiOGG_6"); APP("\272_\274/");
    }
    else if (w[0] <= 0xc1) {
      chdir_("/edicpop/sound/LexThaiOGG_7"); APP("\275_\301/");
    }
    else if (w[0] <= 0xc6) {
      chdir_("/edicpop/sound/LexThaiOGG_8"); APP("\302_\306/");
    }
    else if (w[0] <= 0xca) {
      chdir_("/edicpop/sound/LexThaiOGG_9"); APP("\307_\312/");
    }
    else if (w[0] <= 0xcd) {
      chdir_("/edicpop/sound/LexThaiOGG_10"); APP("\313_\315/");
    }
    else if (w[0] <= 0xe0) {
      chdir_("/edicpop/sound/LexThaiOGG_11"); APP("\316_/");
    }
  } else {
    v->rate = 16000; v->frames = 4; v->chunk = 0x2000;
    APP("nitro:/edicpop/sound/LexEnglishOGG");
    if (w[0] <= 'a') {
      if (w[1] <= 'm') {
        chdir_("/edicpop/sound/LexEnglishOGG_am"); APP("_am/");
      } else if (w[1] <= 'z') {
        chdir_("/edicpop/sound/LexEnglishOGG_az"); APP("_az/");
      }
    }
    else if (w[0] <= 'b') {
      if (w[1] <= 'i') {
        chdir_("/edicpop/sound/LexEnglishOGG_bi"); APP("_bi/");
      } else if (w[1] <= 'z') {
        chdir_("/edicpop/sound/LexEnglishOGG_bz"); APP("_bz/");
      }
    }
    else if (w[0] <= 'c') {
      if (w[1] <= 'l') {
        chdir_("/edicpop/sound/LexEnglishOGG_cl"); APP("_cl/");
      } else if (w[1] <= 'z') {
        chdir_("/edicpop/sound/LexEnglishOGG_cz"); APP("_cz/");
      }
    }
    else if (w[0] <= 'd') {
      if (w[1] < 'i') {
        chdir_("/edicpop/sound/LexEnglishOGG_dir"); APP("_dir/");
      } else if (w[1] == 'i' && w[2] <= 'r') {
        chdir_("/edicpop/sound/LexEnglishOGG_dir"); APP("_dir/");
      } else {
        chdir_("/edicpop/sound/LexEnglishOGG_dzz"); APP("_dzz/");
      }
    }
    else if (w[0] <= 'e') {
      chdir_("/edicpop/sound/LexEnglishOGG_e"); APP("_e/");
    }
    else if (w[0] <= 'f') {
      chdir_("/edicpop/sound/LexEnglishOGG_f"); APP("_f/");
    }
    else if (w[0] <= 'g') {
      chdir_("/edicpop/sound/LexEnglishOGG_g"); APP("_g/");
    }
    else if (w[0] <= 'h') {
      chdir_("/edicpop/sound/LexEnglishOGG_h"); APP("_h/");
    }
    else if (w[0] <= 'i') {
      chdir_("/edicpop/sound/LexEnglishOGG_i"); APP("_i/");
    }
    else if (w[0] <= 'k') {
      chdir_("/edicpop/sound/LexEnglishOGG_j_k"); APP("_j_k/");
    }
    else if (w[0] <= 'l') {
      chdir_("/edicpop/sound/LexEnglishOGG_l"); APP("_l/");
    }
    else if (w[0] <= 'm') {
      if (w[1] <= 'h') {
        chdir_("/edicpop/sound/LexEnglishOGG_mh"); APP("_mh/");
      } else if (w[1] <= 'z') {
        chdir_("/edicpop/sound/LexEnglishOGG_mz"); APP("_mz/");
      }
    }
    else if (w[0] <= 'n') {
      chdir_("/edicpop/sound/LexEnglishOGG_n"); APP("_n/");
    }
    else if (w[0] <= 'o') {
      chdir_("/edicpop/sound/LexEnglishOGG_o"); APP("_o/");
    }
    else if (w[0] <= 'p') {
      if (w[1] <= 'n') {
        chdir_("/edicpop/sound/LexEnglishOGG_pn"); APP("_pn/");
      } else if (w[1] <= 'z') {
        chdir_("/edicpop/sound/LexEnglishOGG_pz"); APP("_pz/");
      }
    }
    else if (w[0] <= 'q') {
      chdir_("/edicpop/sound/LexEnglishOGG_q"); APP("_q/");
    }
    else if (w[0] <= 'r') {
      if (w[1] < 'e') {
        chdir_("/edicpop/sound/LexEnglishOGG_rep"); APP("_rep/");
      } else if (w[1] == 'e' && w[2] <= 'p') {
        chdir_("/edicpop/sound/LexEnglishOGG_rep"); APP("_rep/");
      } else {
        chdir_("/edicpop/sound/LexEnglishOGG_rzz"); APP("_rzz/");
      }
    }
    else if (w[0] <= 's') {
      if (w[1] <= 'e' && w[2] <= 'z') {
        chdir_("/edicpop/sound/LexEnglishOGG_sez"); APP("_sez/");
      } else if (w[1] <= 'o' && (w[1] != 'o' || w[2] <= 'm')) {
        chdir_("/edicpop/sound/LexEnglishOGG_som"); APP("_som/");
      } else if (w[1] <= 't' && (w[1] != 't' || w[2] <= 'i')) {
        chdir_("/edicpop/sound/LexEnglishOGG_sti"); APP("_sti/");
      } else {
        chdir_("/edicpop/sound/LexEnglishOGG_szz"); APP("_szz/");
      }
    }
    else if (w[0] <= 't') {
      if (w[1] <= 'i') {
        chdir_("/edicpop/sound/LexEnglishOGG_ti"); APP("_ti/");
      } else if (w[1] <= 'z') {
        chdir_("/edicpop/sound/LexEnglishOGG_tz"); APP("_tz/");
      }
    }
    else if (w[0] <= 'u') {
      chdir_("/edicpop/sound/LexEnglishOGG_u"); APP("_u/");
    }
    else if (w[0] <= 'v') {
      chdir_("/edicpop/sound/LexEnglishOGG_v"); APP("_v/");
    }
    else if (w[0] <= 'w') {
      chdir_("/edicpop/sound/LexEnglishOGG_w"); APP("_w/");
    }
    else if (w[0] <= 'z') {
      chdir_("/edicpop/sound/LexEnglishOGG_x_z"); APP("_x_z/");
    }
  }
  APP(w);
  APP(".ogg");
  v->opened = false;
  FILE *f = fopen(v->path, "rb");
  if (f) {
    OggVorbis_File ogg;
    v->opened = true;
    if (ov_open(f, &ogg, 0, 0) < 0) {
      v->opened = false;
      puts("Input does not appear to be an Ogg bitstream.");
    }
    ov_comment(&ogg, -1);
    ov_info(&ogg, -1);
    soundEnable();
    v->ended = 0;
    soundPlayed = 1;
    soundFlag0 = false;
    soundFlag1 = false;
    int n = 0;
    while (!v->ended) {
      v->got = ov_read(&ogg, v->decoded, v->chunk, &v->section);
      for (short k = 0; n < v->chunk && k < v->got; k++) {
        v->playing[n] = v->decoded[k];
        n++;
      }
      if (n >= v->chunk || v->got == 0) {
        int id = soundPlaySample(v->playing, SoundFormat_16Bit, v->chunk, v->rate, 0x7f, 0x40, 0, 0);
        soundPlayed = 0;
        timerStart(0, ClockDivider_1024, -0x7fd8 / v->frames, speechTimer);
        while (!soundPlayed) swiWaitForVBlank();
        soundKill(id);
        n = 0;
      }
      if (v->got <= 0) v->ended = 1;
    }
    soundFlag0 = true;
    ov_clear(&ogg);
  } else {
    puts("file not found");
  }
  fclose(f);
}
#undef APP
#undef chdir_

