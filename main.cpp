// Bagh Chal - Allegro 5 port of the original Allegro 4 / Dev-C++ version.
// Game rules and board logic are unchanged; only graphics, input and sound
// were moved to the Allegro 5 API (plus a few bug fixes, see README).

#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_native_dialog.h>
#ifdef _WIN32
#include <allegro5/allegro_windows.h>
#endif

#define SCREEN_W 640
#define SCREEN_H 480
#define VOLUME   0.5f   /* Allegro 4 volume 128 of 255 */

//prototypes of functions
void draw_tiger(int j,int k);
void draw_goat(int j,int k);

void draw_target(int j,int k);
void draw_board();
void reset_bord_player();
void show_bord_player();
void remove_player(int j,int k);
void add_tiger_player(int j,int k);
void add_goat_player(int j,int k);
int check_out_of_bord(int j, int k);
int check_location_available(int j,int k);

int check_up(int j,int k);
int check_down(int j,int k);
int check_left(int j,int k);
int check_right(int j,int k);
int check_up_left(int j,int k);
int check_up_right(int j,int k);
int check_down_left(int j,int k);
int check_down_right(int j,int k);

int check_possible_movement(int j,int k);
int check_possible_jump_movement(int j,int k);
void show_possible_movement(int j,int k);
void show_possible_jump_movement(int j,int k);
int check_movement_ok(int j,int k,int m,int n);
int check_jump_movement_ok(int j,int k,int m,int n);

//mouse location
int getx(int x);
int gety(int y);
int check_game_over();

//bitmaps and sounds
ALLEGRO_BITMAP *pointer;
ALLEGRO_BITMAP *tiger;
ALLEGRO_BITMAP *goat;
ALLEGRO_BITMAP *target;
ALLEGRO_BITMAP *board;
ALLEGRO_FONT   *font;
ALLEGRO_SAMPLE *snd_tiger;
ALLEGRO_SAMPLE *snd_goat;
ALLEGRO_SAMPLE *snd_clapping;
ALLEGRO_SAMPLE *background;

//GLOBAL VARIABLES DECLERATION
int location[5][5];
//misc variables
int turn, count_steps, count_dead_goat=0;
int move_loc[8][2],jump_loc[8][2];   // was [8][1]: code writes index [1]
int tempx,tempy;                     // selected piece
int game_result;                     // 0 playing, 1 goat wins, 2 tiger wins


int check_game_over()
{
    int fixed_tiger=0;
    for(int j=0; j<5;j++)
     for (int k=0; k<5;k++)
      if (location[j][k]==1 &&
          check_possible_movement(j,k)==0 &&
          check_possible_jump_movement(j,k)==0)
         fixed_tiger++;

    if(fixed_tiger==4)
        return 1;          // GOAT WINS
    else if (count_dead_goat >= 5)
        return 2;          // TIGER WINS
    return 0;
}

int getx(int x)
{
    int j;
    if( x>0 && x<95)
    j=0;
    else if( x>105 && x<175)
    j=1;
    else if( x>185 && x<260)
    j=2;
    else if( x>270 && x<345)
    j=3;
    else if( x>355 && x<430)
    j=4;
    else
    j=-1;
    return j;
}
int gety(int y)
{
    int k;
    if( y>0 && y<95)
    k=0;
    else if( y>105 && y<175)
    k=1;
    else if( y>185 && y<260)
    k=2;
    else if( y>270 && y<345)
    k=3;
    else if( y>355 && y<430)
    k=4;
    else
    k=-1;
    return k;
}


int check_jump_movement_ok(int j,int k,int m,int n)
{
  int count=0;
    int ok=0;

    if( check_up(j,k)==2 && check_up(j,k-1)==0)
    {
        jump_loc[count][0]=j;
        jump_loc[count][1]=k-2;
        if(jump_loc[count][0]==m && jump_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_down(j,k)==2 && check_down(j,k+1)==0)
    {
        jump_loc[count][0]=j;
        jump_loc[count][1]=k+2;
        if(jump_loc[count][0]==m && jump_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_left(j,k)==2 && check_left(j-1,k)==0)
    {
        jump_loc[count][0]=j-2;
        jump_loc[count][1]=k;
        if(jump_loc[count][0]==m && jump_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_right(j,k)==2 && check_right(j+1,k)==0)
    {
        jump_loc[count][0]=j+2;
        jump_loc[count][1]=k;
        if(jump_loc[count][0]==m && jump_loc[count][1]==n)
        ok=1;
        count++;
    }
    if((j+k)%2==0)
    {
        if( check_up_left(j,k)==2 && check_up_left(j-1,k-1)==0)
    {
        jump_loc[count][0]=j-2;
        jump_loc[count][1]=k-2;
        if(jump_loc[count][0]==m && jump_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_up_right(j,k)==2  && check_up_right(j+1,k-1)==0)
    {
        jump_loc[count][0]=j+2;
        jump_loc[count][1]=k-2;
        if(jump_loc[count][0]==m && jump_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_down_left(j,k)==2 && check_down_left(j+1,k+1)==0)
    {
        jump_loc[count][0]=j+2;
        jump_loc[count][1]=k+2;
        if(jump_loc[count][0]==m && jump_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_down_right(j,k)==2 && check_down_right(j-1,k+1)==0)
    {
        jump_loc[count][0]=j-2;
        jump_loc[count][1]=k+2;
        if(jump_loc[count][0]==m && jump_loc[count][1]==n)
        ok=1;
        count++;
    }
    }
    return ok;
}
int check_movement_ok(int j,int k,int m,int n)
{
  int count=0;
    int ok=0;
        if( check_up(j,k)==0)
    {
        move_loc[count][0]=j;
        move_loc[count][1]=k-1;
        if(move_loc[count][0]==m && move_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_down(j,k)==0)
    {
        move_loc[count][0]=j;
        move_loc[count][1]=k+1;
        if(move_loc[count][0]==m && move_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_left(j,k)==0)
    {
        move_loc[count][0]=j-1;
        move_loc[count][1]=k;
        if(move_loc[count][0]==m && move_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_right(j,k)==0)
    {
        move_loc[count][0]=j+1;
        move_loc[count][1]=k;
        if(move_loc[count][0]==m && move_loc[count][1]==n)
        ok=1;
        count++;
    }
    if((j+k)%2==0)
    {
        if( check_up_left(j,k)==0)
    {
        move_loc[count][0]=j-1;
        move_loc[count][1]=k-1;
        if(move_loc[count][0]==m && move_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_up_right(j,k)==0)
    {
        move_loc[count][0]=j+1;
        move_loc[count][1]=k-1;
        if(move_loc[count][0]==m && move_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_down_left(j,k)==0)
    {
        move_loc[count][0]=j+1;
        move_loc[count][1]=k+1;
        if(move_loc[count][0]==m && move_loc[count][1]==n)
        ok=1;
        count++;
    }
        if( check_down_right(j,k)==0)
    {
        move_loc[count][0]=j-1;
        move_loc[count][1]=k+1;
        if(move_loc[count][0]==m && move_loc[count][1]==n)
        ok=1;
        count++;
    }
    }

    return ok;
}

void show_possible_jump_movement(int j,int k)
{
    int count=0;
    if( check_up(j,k)==2 && check_up(j,k-1)==0)
    {
        jump_loc[count][0]=j;
        jump_loc[count][1]=k-2;
        draw_target(jump_loc[count][0],jump_loc[count][1]);
        count++;
    }
        if( check_down(j,k)==2 && check_down(j,k+1)==0)
    {
        jump_loc[count][0]=j;
        jump_loc[count][1]=k+2;
        draw_target(jump_loc[count][0],jump_loc[count][1]);
        count++;
    }
        if( check_left(j,k)==2 && check_left(j-1,k)==0)
    {
        jump_loc[count][0]=j-2;
        jump_loc[count][1]=k;
        draw_target(jump_loc[count][0],jump_loc[count][1]);
        count++;
    }
        if( check_right(j,k)==2 && check_right(j+1,k)==0)
    {
        jump_loc[count][0]=j+2;
        jump_loc[count][1]=k;
        draw_target(jump_loc[count][0],jump_loc[count][1]);
        count++;
    }
    if((j+k)%2==0)
    {
        if( check_up_left(j,k)==2 && check_up_left(j-1,k-1)==0)
    {
        jump_loc[count][0]=j-2;
        jump_loc[count][1]=k-2;
        draw_target(jump_loc[count][0],jump_loc[count][1]);
        count++;
    }
        if( check_up_right(j,k)==2  && check_up_right(j+1,k-1)==0)
    {
        jump_loc[count][0]=j+2;
        jump_loc[count][1]=k-2;
        draw_target(jump_loc[count][0],jump_loc[count][1]);
        count++;
    }
        if( check_down_left(j,k)==2 && check_down_left(j+1,k+1)==0)
    {
        jump_loc[count][0]=j+2;
        jump_loc[count][1]=k+2;
        draw_target(jump_loc[count][0],jump_loc[count][1]);
        count++;
    }
        if( check_down_right(j,k)==2 && check_down_right(j-1,k+1)==0)
    {
        jump_loc[count][0]=j-2;
        jump_loc[count][1]=k+2;
        draw_target(jump_loc[count][0],jump_loc[count][1]);
        count++;
    }
    }
}
int check_possible_jump_movement(int j,int k)
{
    int count=0;
    if( check_up(j,k)==2 && check_up(j,k-1)==0)
    {
        jump_loc[count][0]=j;
        jump_loc[count][1]=k-2;
        count++;
    }
        if( check_down(j,k)==2 && check_down(j,k+1)==0)
    {
        jump_loc[count][0]=j;
        jump_loc[count][1]=k+2;
        count++;
    }
        if( check_left(j,k)==2 && check_left(j-1,k)==0)
    {
        jump_loc[count][0]=j-2;
        jump_loc[count][1]=k;
        count++;
    }
        if( check_right(j,k)==2 && check_right(j+1,k)==0)
    {
        jump_loc[count][0]=j+2;
        jump_loc[count][1]=k;
        count++;
    }
    if((j+k)%2==0)
    {
        if( check_up_left(j,k)==2 && check_up_left(j-1,k-1)==0)
    {
        jump_loc[count][0]=j-2;
        jump_loc[count][1]=k-2;
        count++;
    }
        if( check_up_right(j,k)==2  && check_up_right(j+1,k-1)==0)
    {
        jump_loc[count][0]=j+2;
        jump_loc[count][1]=k-2;
        count++;
    }
        if( check_down_left(j,k)==2 && check_down_left(j+1,k+1)==0)
    {
        jump_loc[count][0]=j+2;
        jump_loc[count][1]=k+2;
        count++;
    }
        if( check_down_right(j,k)==2 && check_down_right(j-1,k+1)==0)
    {
        jump_loc[count][0]=j-2;
        jump_loc[count][1]=k+2;
        count++;
    }
    }
    return count;
}


void show_possible_movement(int j,int k)
{
    int count=0;
        if( check_up(j,k)==0)
    {
        move_loc[count][0]=j;
        move_loc[count][1]=k-1;
        draw_target(move_loc[count][0],move_loc[count][1]);
        count++;
    }
        if( check_down(j,k)==0)
    {
        move_loc[count][0]=j;
        move_loc[count][1]=k+1;
        draw_target(move_loc[count][0],move_loc[count][1]);
        count++;
    }
        if( check_left(j,k)==0)
    {
        move_loc[count][0]=j-1;
        move_loc[count][1]=k;
        draw_target(move_loc[count][0],move_loc[count][1]);
        count++;
    }
        if( check_right(j,k)==0)
    {
        move_loc[count][0]=j+1;
        move_loc[count][1]=k;
        draw_target(move_loc[count][0],move_loc[count][1]);
        count++;
    }
    if((j+k)%2==0)
    {
        if( check_up_left(j,k)==0)
    {
        move_loc[count][0]=j-1;
        move_loc[count][1]=k-1;
        draw_target(move_loc[count][0],move_loc[count][1]);
        count++;
    }
        if( check_up_right(j,k)==0)
    {
        move_loc[count][0]=j+1;
        move_loc[count][1]=k-1;
        draw_target(move_loc[count][0],move_loc[count][1]);
        count++;
    }
        if( check_down_left(j,k)==0)
    {
        move_loc[count][0]=j+1;
        move_loc[count][1]=k+1;
        draw_target(move_loc[count][0],move_loc[count][1]);
        count++;
    }
        if( check_down_right(j,k)==0)
    {
        move_loc[count][0]=j-1;
        move_loc[count][1]=k+1;
        draw_target(move_loc[count][0],move_loc[count][1]);
        count++;
    }
    }
}

int check_possible_movement(int j,int k)
{
    int count=0;
        if( check_up(j,k)==0)
    {
        move_loc[count][0]=j;
        move_loc[count][1]=k-1;
        count++;
    }
        if( check_down(j,k)==0)
    {
        move_loc[count][0]=j;
        move_loc[count][1]=k+1;
        count++;
    }
        if( check_left(j,k)==0)
    {
        move_loc[count][0]=j-1;
        move_loc[count][1]=k;
        count++;
    }
        if( check_right(j,k)==0)
    {
        move_loc[count][0]=j+1;
        move_loc[count][1]=k;
        count++;
    }
    if((j+k)%2==0)
    {
        if( check_up_left(j,k)==0)
    {
        move_loc[count][0]=j-1;
        move_loc[count][1]=k-1;
        count++;
    }
        if( check_up_right(j,k)==0)
    {
        move_loc[count][0]=j+1;
        move_loc[count][1]=k-1;
        count++;
    }
        if( check_down_left(j,k)==0)
    {
        move_loc[count][0]=j+1;
        move_loc[count][1]=k+1;
        count++;
    }
        if( check_down_right(j,k)==0)
    {
        move_loc[count][0]=j-1;
        move_loc[count][1]=k+1;
        count++;
    }
    }
    return count;
}



int check_down_right(int j,int k)
{
  return check_location_available(j-1,k+1);
}
int check_down_left(int j,int k)
{
    return check_location_available(j+1,k+1);
}
int check_up_right(int j,int k)
{
    return check_location_available(j+1,k-1);
}
int check_up_left(int j,int k)
{
    return check_location_available(j-1,k-1);
}
int check_right(int j,int k)
{
    return check_location_available(j+1,k);
}
int check_left(int j,int k)
{
    return check_location_available(j-1,k);
}
int check_down(int j,int k)
{
  return check_location_available(j,k+1);
}
int check_up(int j,int k)
{
    return check_location_available(j,k-1);
}

int check_location_available(int j,int k)
{
    if (check_out_of_bord(j, k)==0)
       return 3;
    return location[j][k];
}

int check_out_of_bord(int j, int k)
{
    if (j>4||k>4||j<0||k<0)
       return 0;
    return 1;
}

void remove_player(int j,int k)
{
     location[j][k]=0;
}
void add_tiger_player(int j,int k)
{
     location[j][k]=1;
}
void add_goat_player(int j,int k)
{
     location[j][k]=2;
}
void reset_bord_player()
{
    for (int j=0;j<=4 ;j++)
     for (int k=0 ;k<=4;k++)
     {
         if ((j==4&&k==0)||(j==4&&k==4)||(j==0&&k==4)||(j==0&&k==0))
            add_tiger_player(j,k);
         else
            remove_player(j,k);
     }
}


/* ---------------------------------------------------------------- drawing */

void draw_board()
{
    al_draw_bitmap(board,0,0,0);
}
void draw_target(int j,int k)
{
    al_draw_bitmap(target,j*95-5,k*95-5,0);
}
// board intersection (j,k) is at (33+95j, 35+95k); sprites are centred on it
void draw_tiger(int j,int k)
{
    al_draw_bitmap(tiger,j*95+33-al_get_bitmap_width(tiger)/2,
                         k*95+35-al_get_bitmap_height(tiger)/2,0);
}
void draw_goat(int j,int k)
{
    al_draw_bitmap(goat,j*95+33-al_get_bitmap_width(goat)/2,
                        k*95+35-al_get_bitmap_height(goat)/2,0);
}

static void draw_text(int x,int y,const char *s)
{
    al_draw_text(font,al_map_rgb(255,255,255),x,y,0,s);
}

// draws the whole frame (Allegro 5 redraws every frame, no erase-by-overdraw)
void show_bord_player()
{
    al_clear_to_color(al_map_rgb(0,0,0));
    draw_board();
    for (int j=0;j<=4 ;j++)
     for (int k=0 ;k<=4;k++)
     {
         if (location[j][k]==1)
            draw_tiger(j,k);
         else if(location[j][k]==2)
            draw_goat(j,k);
     }

    if (turn==11)
    {
        show_possible_jump_movement(tempx,tempy);
        show_possible_movement(tempx,tempy);
    }
    else if (turn==22)
        show_possible_movement(tempx,tempy);

    const char *msg = "";
    switch (turn)
    {
        case 1:  msg="TIGER'S TURN";     break;
        case 11: msg="FIND TIGER PLACE"; break;
        case 2:  msg="GOAT'S TURN";      break;
        case 22: msg="FIND GOAT PLACE";  break;
    }
    if (game_result==0)
        draw_text(480,1,msg);

    char buf[64];
    snprintf(buf,sizeof buf,"GOATS PLACED: %d/20",count_steps);
    draw_text(480,60,buf);
    snprintf(buf,sizeof buf,"GOATS EATEN:  %d",count_dead_goat);
    draw_text(480,72,buf);

    if (game_result==1)
        draw_text(480,30,"GOAT WINS");
    else if (game_result==2)
        draw_text(480,30,"TIGER WINS");
    if (game_result!=0)
        draw_text(480,10,"PLAY AGAIN?(Y/N)");

    al_flip_display();
}

/* ---------------------------------------------------------------- sound */

static void play(ALLEGRO_SAMPLE *s)
{
    if (s)
        al_play_sample(s,VOLUME,0.0f,1.0f,ALLEGRO_PLAYMODE_ONCE,NULL);
}

/* ---------------------------------------------------------------- game */

void new_game()
{
    count_dead_goat = 0;
    count_steps = 0;
    game_result = 0;
    reset_bord_player();
    turn=2;
}

// one left click at screen position (mx,my); same rules as the original loop
void handle_click(int mx,int my)
{
    int j=getx(mx), k=gety(my);
    int temp_player=check_location_available(j,k);   // was getx(my): bug
    if (temp_player==3)
        return;

    if ((turn==1 || turn==11) && temp_player==1)
    {
        // select (or re-select) a tiger, only if it can move
        if (check_possible_movement(j,k)+check_possible_jump_movement(j,k)>0)
        {
            tempx=j; tempy=k;
            turn=11;
        }
    }
    else if(turn==11 && temp_player==0)
    {
        if(check_movement_ok(tempx,tempy,j,k)==1)
        {
            add_tiger_player(j,k);
            remove_player(tempx,tempy);
            play(snd_tiger);
            turn=2;
        }
        else if(check_jump_movement_ok(tempx,tempy,j,k)==1)
        {
            add_tiger_player(j,k);
            remove_player(tempx,tempy);
            remove_player((tempx+j)/2,(tempy+k)/2);
            play(snd_tiger);
            count_dead_goat++;
            turn=2;
        }
    }
    else if((turn==2 || turn==22) && temp_player==2 && count_steps>=20)
    {
        // select (or re-select) a goat, only if it can move
        if (check_possible_movement(j,k)>0)
        {
            tempx=j; tempy=k;
            turn=22;
        }
    }
    else if(turn==22 && temp_player==0)
    {
        if(check_movement_ok(tempx,tempy,j,k)==1)
        {
            add_goat_player(j,k);
            remove_player(tempx,tempy);
            play(snd_goat);
            turn=1;
        }
    }
    else if(turn==2 && temp_player==0 && count_steps<20)
    {
        count_steps++;
        add_goat_player(j,k);
        play(snd_goat);
        turn=1;
    }
}

// replace one exact colour with another (used for the DOS-style palette)
static void recolor(ALLEGRO_BITMAP *b, ALLEGRO_COLOR from, ALLEGRO_COLOR to)
{
    unsigned char fr,fg,fb,fa;
    al_unmap_rgba(from,&fr,&fg,&fb,&fa);
    al_lock_bitmap(b,ALLEGRO_PIXEL_FORMAT_ANY,ALLEGRO_LOCK_READWRITE);
    al_set_target_bitmap(b);
    for (int y=0;y<al_get_bitmap_height(b);y++)
     for (int x=0;x<al_get_bitmap_width(b);x++)
     {
         unsigned char r,g,bl,a;
         al_unmap_rgba(al_get_pixel(b,x,y),&r,&g,&bl,&a);
         if (r==fr && g==fg && bl==fb && a==fa)
             al_put_pixel(x,y,to);
     }
    al_unlock_bitmap(b);
}

// old DOS look: black board, bright white lines, EGA yellow move markers
static void make_dos_style(ALLEGRO_DISPLAY *display)
{
    ALLEGRO_COLOR black =al_map_rgb(0,0,0);
    ALLEGRO_COLOR white =al_map_rgb(255,255,255);
    ALLEGRO_COLOR temp  =al_map_rgb(1,2,3);
    ALLEGRO_COLOR yellow=al_map_rgb(255,255,85);

    recolor(board,black,temp);     // swap black and white
    recolor(board,white,black);
    recolor(board,temp,white);
    recolor(target,black,yellow);

    al_set_target_backbuffer(display);
}

static ALLEGRO_BITMAP *load_sprite(const char *file)
{
    ALLEGRO_BITMAP *b=al_load_bitmap(file);
    if (b)
        al_convert_mask_to_alpha(b,al_map_rgb(255,0,255));  // masked_blit colour
    return b;
}

int main(int argc, char **argv)
{
    (void)argc; (void)argv;

    //initialize allegro
    if (!al_init())
        return 1;
    al_install_keyboard();
    al_install_mouse();
    al_init_image_addon();
    al_init_font_addon();
    al_init_native_dialog_addon();

    // load data files from the folder the .exe is in
    ALLEGRO_PATH *dir=al_get_standard_path(ALLEGRO_RESOURCES_PATH);
    al_change_directory(al_path_cstr(dir,ALLEGRO_NATIVE_PATH_SEP));
    al_destroy_path(dir);

    //sound is optional: the game still runs without an audio device
    bool have_audio = al_install_audio() && al_init_acodec_addon() && al_reserve_samples(8);

    //640x480 window
    al_set_new_display_flags(ALLEGRO_WINDOWED);
    ALLEGRO_DISPLAY *display=al_create_display(SCREEN_W,SCREEN_H);
    if (!display)
    {
        al_show_native_message_box(NULL,"Bagh Chal","Error","Could not create the window.",NULL,ALLEGRO_MESSAGEBOX_ERROR);
        return 1;
    }
    al_set_window_title(display,"Bagh Chal");
#ifdef _WIN32
    // title bar / taskbar icon: the tiger icon built into the .exe (bagh_chal.rc)
    {
        HWND hwnd=al_get_win_window_handle(display);
        HINSTANCE inst=GetModuleHandle(NULL);
        HICON big  =(HICON)LoadImageA(inst,"allegro_icon",IMAGE_ICON,GetSystemMetrics(SM_CXICON),GetSystemMetrics(SM_CYICON),0);
        HICON small=(HICON)LoadImageA(inst,"allegro_icon",IMAGE_ICON,GetSystemMetrics(SM_CXSMICON),GetSystemMetrics(SM_CYSMICON),0);
        if (big)   SendMessage(hwnd,WM_SETICON,ICON_BIG,(LPARAM)big);
        if (small) SendMessage(hwnd,WM_SETICON,ICON_SMALL,(LPARAM)small);
    }
#endif

    pointer=load_sprite("pointer.bmp");
    board  =al_load_bitmap("bord.bmp");
    tiger  =load_sprite("tiger.bmp");
    goat   =load_sprite("goat.bmp");
    target =load_sprite("target.bmp");
    font   =al_create_builtin_font();
    if (!pointer || !board || !tiger || !goat || !target || !font)
    {
        al_show_native_message_box(display,"Bagh Chal","Error",
            "Could not load the game images (bord.bmp, tiger.bmp, goat.bmp, target.bmp, pointer.bmp).\n"
            "Keep them in the same folder as the .exe.",NULL,ALLEGRO_MESSAGEBOX_ERROR);
        return 1;
    }

    make_dos_style(display);

    if (have_audio)
    {
        snd_tiger   =al_load_sample("tiger.WAV");
        snd_goat    =al_load_sample("goat.WAV");
        snd_clapping=al_load_sample("clapping.WAV");
        background  =al_load_sample("background.WAV");
    }

    // mouse
    ALLEGRO_MOUSE_CURSOR *cursor=al_create_mouse_cursor(pointer,0,0);
    if (cursor)
        al_set_mouse_cursor(display,cursor);

    ALLEGRO_TIMER *timer=al_create_timer(1.0/60);
    ALLEGRO_EVENT_QUEUE *queue=al_create_event_queue();
    al_register_event_source(queue,al_get_display_event_source(display));
    al_register_event_source(queue,al_get_keyboard_event_source());
    al_register_event_source(queue,al_get_mouse_event_source());
    al_register_event_source(queue,al_get_timer_event_source(timer));

    //background sound
    if (background)
        al_play_sample(background,VOLUME,0.0f,1.0f,ALLEGRO_PLAYMODE_LOOP,NULL);

    new_game();
    al_start_timer(timer);

    bool running=true, redraw=true;
    while (running)
    {
        ALLEGRO_EVENT ev;
        al_wait_for_event(queue,&ev);

        switch (ev.type)
        {
        case ALLEGRO_EVENT_DISPLAY_CLOSE:
            running=false;
            break;

        case ALLEGRO_EVENT_KEY_DOWN:
            if (ev.keyboard.keycode==ALLEGRO_KEY_ESCAPE)
                running=false;
            else if (game_result!=0 && ev.keyboard.keycode==ALLEGRO_KEY_Y)
                new_game();
            else if (game_result!=0 && ev.keyboard.keycode==ALLEGRO_KEY_N)
                running=false;
            break;

        case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN:
            if (game_result!=0)
                break;
            if (ev.mouse.button==1)
            {
                handle_click(ev.mouse.x,ev.mouse.y);
                game_result=check_game_over();
                if (game_result!=0)
                {
                    show_bord_player();
                    play(snd_clapping);
                    char msg[64];
                    if (game_result==1)
                        snprintf(msg,sizeof msg,"All 4 tigers are trapped.\nGOAT WINS");
                    else
                        snprintf(msg,sizeof msg,"Goats dead = %d\nTIGER WINS",count_dead_goat);
                    al_show_native_message_box(display,"Bagh Chal","Game over",msg,NULL,0);
                }
            }
            else if (ev.mouse.button==2)
            {
                // right click: put the selected piece back
                if (turn==11) turn=1;
                if (turn==22) turn=2;
            }
            break;

        case ALLEGRO_EVENT_TIMER:
            redraw=true;
            break;
        }

        if (redraw && al_is_event_queue_empty(queue))
        {
            redraw=false;
            show_bord_player();
        }
    }

    al_destroy_event_queue(queue);
    al_destroy_timer(timer);
    if (cursor) al_destroy_mouse_cursor(cursor);
    if (have_audio)
    {
        al_stop_samples();
        if (snd_tiger)    al_destroy_sample(snd_tiger);
        if (snd_goat)     al_destroy_sample(snd_goat);
        if (snd_clapping) al_destroy_sample(snd_clapping);
        if (background)   al_destroy_sample(background);
    }
    al_destroy_font(font);
    al_destroy_bitmap(pointer);
    al_destroy_bitmap(board);
    al_destroy_bitmap(tiger);
    al_destroy_bitmap(goat);
    al_destroy_bitmap(target);
    al_destroy_display(display);
    return 0;
}
