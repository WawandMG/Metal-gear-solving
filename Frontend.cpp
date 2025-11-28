#include "Frontend.h"

sf::Color Start_button = { 121, 45, 35 };
sf::Color Note = { 237,231,217 };
sf::Color Time_left = { 190,9,27 };
sf::Color Time_not_left = { 58,8,28 };
sf::Color Bar_back = { 3, 8, 6 };
sf::Color Health_bar = { 11, 213, 147 };
sf::Color Boss_bar = { 204, 0, 5 };
int duration = 0;

int ENCOUNTER = 0;
int ENEMY = 0;

bool title = true;

bool Solid_turn = false;

bool Alive_snake = true;

std::string Input;
std::string Quest;

int CUR_SCREEN = 0;
bool Cont = true;

clock_t start = clock();
clock_t Last_spoke = clock();
bool Speaker_sprite = false;

int CUR_CALL = 0;
int CUR_PHRASE = 0;

// 5, 7, 10, 13, 15
std::vector<std::vector<std::string>> CODEC_CALLS = {
    {"Codec\\open.mp3","Codec\\Colonel_1_1.wav", "Codec\\Colonel_1_2.wav", "Codec\\Colonel_1_3.wav", "Codec\\Snake_1_1.wav", "Codec\\Colonel_1_4.wav",
    "Codec\\Snake_1_2.wav", "Codec\\Colonel_1_5.wav", "Codec\\Colonel_1_6.wav", "Codec\\Snake_1_3.wav", "Codec\\Colonel_1_7.wav",
    "Codec\\Colonel_1_8.wav", "Codec\\Snake_1_4.wav", "Codec\\Colonel_1_9.wav", "Codec\\Colonel_1_10.wav", "Codec\\Colonel_1_11.wav", "Codec\\Snake_1_5.wav", "Codec\\close.mp3"},
    {}
};
std::vector<std::pair<std::string, std::string>> Codec_icons = {
    {"Codec\\Sprites\\Colonel_1.png", "Codec\\Sprites\\Colonel_2.png"},
    {"Codec\\Sprites\\Snake_1.png", "Codec\\Sprites\\Snake_2.png"}
};






void Frontend::Frontend() {
    sf::RenderWindow window(sf::VideoMode(1500, 900), L"Metal_gear_solving", sf::Style::Default);
    window.setVerticalSyncEnabled(true);
    bool Question_generated = false;

    Humanoid Solid_snake;

    std::vector <std::vector<Enemy>> encounters;
    Init_enemies(encounters);
    Input = "> ";
    
    srand(time(NULL));


    sf::Music Sound_effects;
    Sound_effects.openFromFile("Konami_intro.mp3");
    Sound_effects.play();
    sf::Music Extra_sound_effects;
    sf::Music Dialogue;

    int NEXT_SCREEN;


    ENCOUNTER = 0;
    int i = 0;
    while (window.isOpen()) {
        sf::Event event;
        if (CUR_SCREEN == 0) { // Тайтл скрин
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    Sound_effects.stop();
                    window.close();
                }
                else if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                    Sound_effects.stop();
                    Sound_effects.openFromFile("Start.wav");
                    Sound_effects.setVolume(200);
                    Sound_effects.play();
                    CUR_SCREEN = 4;
                    NEXT_SCREEN = 2;
                }
                else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.x >= 550 && event.mouseButton.x <= 950 && event.mouseButton.y >= 800 && event.mouseButton.y <= 875) {
                    Sound_effects.stop();
                    Sound_effects.openFromFile("Start.wav");
                    Sound_effects.setVolume(200);
                    Sound_effects.play();
                    CUR_SCREEN = 4;
                    NEXT_SCREEN = 2;
                }

            }
            window.clear();
            render_main_menu(window);
            window.display();
        }
        else if (CUR_SCREEN == 1) { // Игра
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed)
                    window.close();
                
                if (event.key.code == sf::Keyboard::Backspace && event.type == sf::Event::KeyPressed) {
                    if (Input.size() > 2) {
                        if (Input[Input.size() - 1] == '\n') {
                            Input.pop_back();
                        }
                        Input.pop_back();
                    }
                }
                else if (event.key.code == sf::Keyboard::Enter && event.type == sf::Event::KeyPressed) {
                    if (encounters[ENCOUNTER][ENEMY].Check_answer(Input)) {
                        encounters[ENCOUNTER][ENEMY].hp_damage(Solid_snake.get_damage());
                        Solid_snake.hp_damage(-5);
                    }
                    else {
                        Solid_snake.hp_damage(encounters[ENCOUNTER][ENEMY].get_damage());
                    }
                    Alive_snake = Solid_snake.IsAlive();

                    if (!encounters[ENCOUNTER][ENEMY].IsAlive()) {
                        Extra_sound_effects.openFromFile("Enemy_death.mp3");
                        Extra_sound_effects.play();
                        ENEMY++;
                        if (ENCOUNTER >= encounters.size()) {
                            CUR_SCREEN = 4;
                            NEXT_SCREEN = 5;
                            Sound_effects.openFromFile("The Saga of Solid Snake.mp3");
                        }
                        if (ENEMY >= encounters[ENCOUNTER].size()) {
                            ENEMY = 0;
                            ENCOUNTER++;
                        }
                        if (ENCOUNTER >= encounters.size()) {
                            CUR_SCREEN = 4;
                            NEXT_SCREEN = 5;
                            Sound_effects.openFromFile("The Saga of Solid Snake.mp3");
                        }
                    }

                    Question_generated = false;
                    Solid_turn = true;
                    Input = "> ";
                }
                else if (event.type == sf::Event::KeyPressed && event.text.unicode != sf::Keyboard::Backspace) {
                    if (event.text.unicode >= sf::Keyboard::Num0 && event.text.unicode <= sf::Keyboard::Num9 && Input.size() < 14) {
                        Input += event.text.unicode - 26 + '0';
                    }
                }


            }
            window.clear();
            Render(window);
            if (ENCOUNTER < encounters.size() && !encounters[ENCOUNTER][ENEMY].IsAlive()) {
                Extra_sound_effects.openFromFile("Enemy_death.mp3");
                Extra_sound_effects.play();
                ENEMY++;
                if (ENCOUNTER >= encounters.size()) {
                    CUR_SCREEN = 4;
                    NEXT_SCREEN = 5;
                    Sound_effects.openFromFile("The Saga of Solid Snake.mp3");
                }
                if (ENEMY >= encounters[ENCOUNTER].size()) {
                    ENEMY = 0;
                    ENCOUNTER++;
                }
                if (ENCOUNTER >= encounters.size()) {
                    CUR_SCREEN = 4;
                    NEXT_SCREEN = 5;
                    Sound_effects.openFromFile("The Saga of Solid Snake.mp3");
                }
            }
            if (Solid_turn) {
                // обработка событий
                Solid_turn = false;
            }
            if (ENCOUNTER < encounters.size() && !Solid_turn) {
                if (!Question_generated) {
                    Quest = encounters[ENCOUNTER][ENEMY].Generate_question();
                    Question_generated = true;
                }
                if (encounters[ENCOUNTER][ENEMY].Time_passed() >= encounters[ENCOUNTER][ENEMY].time_for_answer * CLOCKS_PER_SEC) {
                    Solid_snake.hp_damage(encounters[ENCOUNTER][ENEMY].get_damage());
                    Solid_turn = true;
                    Question_generated = false;

                }
                Render_enemy_turn(window, encounters[ENCOUNTER][ENEMY]);

            }
            if (ENCOUNTER < encounters.size()) {
                encounters[ENCOUNTER][ENEMY].render(window);
                Solid_snake.render(window);
            }

            if (ENCOUNTER < encounters.size()) {
                Render_Stats(window, Solid_snake, encounters[ENCOUNTER][ENEMY]);
            }
            window.display();

            if (!Alive_snake) {
                Sound_effects.openFromFile("Game_over.mp3");
                Sound_effects.play();
                CUR_SCREEN = 4;
                NEXT_SCREEN = 3;
            }
        }
        else if (CUR_SCREEN == 2) { // Кодек

            while (window.pollEvent(event)) {
                if ((event.type == sf::Event::Closed)) {
                    window.close();
                }
                if (event.key.code == sf::Keyboard::Enter && event.type == sf::Event::KeyPressed) {
                    CUR_PHRASE++;
                    Dialogue.stop();
                    if (CUR_CALL >= CODEC_CALLS.size() || CUR_PHRASE >= CODEC_CALLS[CUR_CALL].size()) {
                        break;
                    }
                }

            }

            if (Dialogue.getStatus() != sf::SoundSource::Playing) {
                //if (CUR_CALL >= CODEC_CALLS.size()) {
                //    return;
                //}
                if (CUR_CALL >= CODEC_CALLS.size() || CUR_PHRASE >= CODEC_CALLS[CUR_CALL].size()) {
                    CUR_CALL++;
                    CUR_PHRASE = 0;
                    CUR_SCREEN = 4;
                    NEXT_SCREEN = 1;
                    continue;
                }
                Dialogue.openFromFile(CODEC_CALLS[CUR_CALL][CUR_PHRASE]);
                Dialogue.play();
                CUR_PHRASE++;
                if (CUR_CALL >= CODEC_CALLS.size() || CUR_PHRASE >= CODEC_CALLS[CUR_CALL].size()) {
                    CUR_CALL++;
                    CUR_PHRASE = 0;
                    CUR_SCREEN = 4;
                    NEXT_SCREEN = 1;
                    continue;
                }
                
            }
            int Speaker_ind = -1;
            int Other_speaker = 0;
            if (CUR_PHRASE - 1 >= 0 && CUR_PHRASE + 1 < CODEC_CALLS[CUR_CALL].size()) {
                if (CODEC_CALLS[CUR_CALL][CUR_PHRASE - 1][6] == 'S') {
                    Speaker_ind = 1;
                }
                else if (CODEC_CALLS[CUR_CALL][CUR_PHRASE - 1][6] == 'C') {
                    Speaker_ind = 0;
                }
            }
            Render_codec(window, Other_speaker);
            Render_speaker(window, Speaker_ind);
            window.display();
        }
        else if (CUR_SCREEN == 3) {
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                }
                if (event.type == sf::Event::MouseButtonPressed) {
                    if (event.mouseButton.x >= 430 && event.mouseButton.x <= 640 && event.mouseButton.y >= 440 && event.mouseButton.y <= 480) {
                        Alive_snake = true;
                        NEXT_SCREEN = 1;
                        CUR_SCREEN = 0;
                        ENCOUNTER = 0;
                        ENEMY = 0;
                        CUR_CALL = 0;
                        CUR_PHRASE = 0;
                        Solid_turn = false;
                        Init_enemies(encounters);
                        Solid_snake.set_hp(Solid_snake.get_max_hp());
                    }
                    else if (event.mouseButton.x >= 860 && event.mouseButton.x <= 1070 && event.mouseButton.y >= 440 && event.mouseButton.y <= 480) {
                        window.close();
                    }
                }
                else {
                    if (event.mouseButton.x >= 430 && event.mouseButton.x <= 640 && event.mouseButton.y >= 440 && event.mouseButton.y <= 480) {
                        if (Cont == false) {
                            Extra_sound_effects.openFromFile("Change_opt.wav");
                            Extra_sound_effects.play();
                        }
                        Cont = true;
                    }
                    else if (event.mouseButton.x >= 860 && event.mouseButton.x <= 1070 && event.mouseButton.y >= 440 && event.mouseButton.y <= 480) {
                        if (Cont == true) {
                            Extra_sound_effects.openFromFile("Change_opt.wav");
                            Extra_sound_effects.play();
                        }
                        Cont = false;
                    }
                }

                if (event.type == sf::Event::KeyPressed && (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::Left)) {
                    Extra_sound_effects.openFromFile("Change_opt.wav");
                    Extra_sound_effects.setVolume(150);
                    Extra_sound_effects.play();
                    Extra_sound_effects.setVolume(100);
                    Cont = !Cont;
                }
                else if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                    if (Cont) {
                        Alive_snake = true;
                        NEXT_SCREEN = 1;
                        CUR_SCREEN = 0;
                        ENCOUNTER = 0;
                        ENEMY = 0;
                        CUR_CALL = 0;
                        CUR_PHRASE = 0;
                        Solid_turn = false;
                        Init_enemies(encounters);
                        Solid_snake.set_hp(Solid_snake.get_max_hp());
                    }
                    else {
                        window.close();
                    }
                }
            }
            Render_death(window, i);
            if (i > 0) {
                i -= 3;
            }
            window.display();
        }
        else if (CUR_SCREEN == 4) { // фейд
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                }
            }
            if (i <= 150) {
                render_fade(window);
                i++;
            }
            else {
                CUR_SCREEN = NEXT_SCREEN;
                if (CUR_SCREEN == 2) {
                    NEXT_SCREEN = 1;
                }
                if (CUR_SCREEN == 3) {
                    i = 255;
                }
                else {
                    i = 0;
                }
            }
            window.display();
        } 
        else if (CUR_SCREEN == 5) {
            if (Sound_effects.getStatus() != sf::Music::Status::Playing) {
                Sound_effects.play();
                Sound_effects.setPlayingOffset(sf::microseconds(5 * 1000 * 1000));
            }
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                    Sound_effects.stop();
                }
                
            }
            window.clear();
            Render(window, "Ending.png");
            window.display();
        }

    }

}

void Frontend::render_fade(sf::RenderWindow& window) {
    sf::RectangleShape rect;
    rect.setFillColor({ 0, 0, 0, 30 });
    rect.setSize(sf::Vector2f(1500, 900));
    rect.setPosition(sf::Vector2f(0, 0));
    window.draw(rect);
}

void Frontend::render_main_menu(sf::RenderWindow& window) {
    sf::Texture menu;
    menu.loadFromFile("Main_menu_new.png");

    sf::RectangleShape rect;
    rect.setSize(sf::Vector2f(1500, 900));
    rect.setPosition(sf::Vector2f(0, 0));
    rect.setTexture(&menu);
    window.draw(rect);

    sf::Texture nw;
    rect.setTexture(&nw);
    rect.setFillColor(Start_button);
    rect.setSize(sf::Vector2f(400, 75));
    rect.setPosition(sf::Vector2f(550, 800));
    window.draw(rect);

    sf::Font fnt;
    Init(fnt);
    sf::Text txt;
    txt.setFont(fnt);
    txt.setPosition(sf::Vector2f(675, 810));
    txt.setCharacterSize(40);
    txt.setFillColor(Note);
    txt.setString("Start");
    txt.setScale(sf::Vector2f(0.5, 1));
    window.draw(txt);
}


void Frontend::Render(sf::RenderWindow& window, std::string Back) {
    window.clear(sf::Color::White);
    sf::Texture Background_texture;
    Background_texture.create(1500, 900);
    Background_texture.loadFromFile(Back);
    sf::Sprite Background;
    Background.setPosition(0, 0);
    Background.setTexture(Background_texture);
    window.draw(Background);

}
void Frontend::Render_Stats(sf::RenderWindow& window, Humanoid& Hero, Enemy& Unit) {
    sf::RectangleShape rect;
    rect.setFillColor(Bar_back);
    rect.setSize(sf::Vector2f(350, 17));
    rect.setScale(sf::Vector2f(1, 1));
    rect.setPosition(sf::Vector2f(50, 50));
    window.draw(rect);

    rect.setSize(sf::Vector2f(500, 17));
    rect.setScale(sf::Vector2f(1, 1));
    rect.setPosition(sf::Vector2f(50, 75));
    window.draw(rect);

    rect.setFillColor(Health_bar);
    rect.setSize(sf::Vector2f(350, 17));
    rect.setScale(sf::Vector2f(Hero.Percent_of_hp(), 1));
    rect.setPosition(sf::Vector2f(50, 50));
    window.draw(rect);

    rect.setFillColor(Boss_bar);
    rect.setSize(sf::Vector2f(500, 17));
    rect.setScale(sf::Vector2f(Unit.Percent_of_hp(), 1));
    rect.setPosition(sf::Vector2f(50, 75));
    window.draw(rect);
}
void Frontend::Render_enemy_turn(sf::RenderWindow& window, Enemy unit) {
    sf::RectangleShape rect;
    rect.setFillColor(Time_not_left);
    rect.setSize(sf::Vector2f(300, 50));
    rect.setPosition(sf::Vector2f(1150, 400));
    window.draw(rect);

    rect.setFillColor(Note);
    rect.setSize(sf::Vector2f(300, 200));
    rect.setPosition(sf::Vector2f(1150, 190));
    window.draw(rect);

    rect.setFillColor(sf::Color::Red);
    rect.setSize(sf::Vector2f(300, 50));
    rect.setPosition(sf::Vector2f(1150, 400));
    double Scale = 1 - unit.TimeLeft_to_TotalTime();
    rect.setScale(sf::Vector2f(Scale, 1));
    window.draw(rect);

    sf::Font fnt;
    Init(fnt);
    sf::Text txt;
    txt.scale(sf::Vector2f(0.5, 1));
    txt.setFont(fnt);

    //txt.setFillColor(Time_not_left);
    //txt.setString("Man i am so metal gear rn");
    //txt.setCharacterSize(30);
    //txt.setPosition(sf::Vector2f(20, 350));
    //window.draw(txt);

    txt.setString(Quest);
    txt.setFillColor(Time_not_left);
    txt.setCharacterSize(30);
    txt.setPosition(sf::Vector2f(1150, 190));
    window.draw(txt);


    //Input

    txt.setString(Input);
    txt.setFillColor(Time_not_left);
    txt.setCharacterSize(30);
    txt.setPosition(sf::Vector2f(1150, 300));

    window.draw(txt);
}


void Frontend::Render_death(sf::RenderWindow& window, int i) {
    sf::RectangleShape rect;
    rect.setSize(sf::Vector2f(1500, 900));
    rect.setPosition(sf::Vector2f(0, 0));

    sf::Texture txt;
    if (Cont) {
        txt.loadFromFile("Game_over_continue.png");
    }
    else {
        txt.loadFromFile("Game_over_exit.png");
    }

    rect.setTexture(&txt);

    window.draw(rect);

    rect.setFillColor({ 0, 0, 0, sf::Uint8(i) });
    rect.setTexture(NULL);
    window.draw(rect);
}


void Frontend::Render_codec(sf::RenderWindow& window, int Speaker_ind) {
    sf::RectangleShape rect;
    rect.setSize(sf::Vector2f(1500, 900));
    rect.setPosition(sf::Vector2f(0, 0));

    sf::Texture txt;
    txt.loadFromFile("Codec_screen_2.png");
    rect.setTexture(&txt);
    window.draw(rect);
    //Левый верх первого окна - 135 135 а правый низ 385 595 то есть [250:460]
    //Правый верх первого окна - 1115 135 а правый низ 1375 595 то есть [260:460]
    sf::Sprite Call;
    txt.loadFromFile(Codec_icons[Speaker_ind].first);
    if (Speaker_ind >= 0 && Speaker_ind < Codec_icons.size()) {
        Call.setPosition(sf::Vector2f(135, 135));
        Call.setTexture(txt);
        Call.setScale(250.0 / 414, 460.0 / 629);
        window.draw(Call);
    }
    txt.loadFromFile(Codec_icons[1].first);
    Call.setPosition(sf::Vector2f(1115, 135));
    Call.setTexture(txt);
    Call.setScale(260.0 / 414, 460.0 / 629);
    window.draw(Call);
}

void Frontend::Render_speaker(sf::RenderWindow& window, int Speaker_ind) {
    if (Speaker_ind < 0 || Speaker_ind > Codec_icons.size()) {
        return;
    }
    Speaker_sprite = !Speaker_sprite;
    sf::Texture txt;
    txt.loadFromFile(Codec_icons[Speaker_ind].second);
    sf::Sprite Call;
    if (clock() - Last_spoke >= 200 && Speaker_sprite) {
        if (Speaker_ind == 1) {
            Call.setPosition(sf::Vector2f(1115, 135));
            Call.setTexture(txt);
            Call.setScale(260.0 / 414, 460.0 / 629);
            
        } else {
            Call.setPosition(sf::Vector2f(135, 135));
            Call.setTexture(txt);
            Call.setScale(250.0 / 414, 460.0 / 629);
        }
        
        window.draw(Call);
        Last_spoke = clock();
    }
    
}


void Frontend::Init_enemies(std::vector<std::vector<Enemy>>& encounters) {
    encounters.clear();
    sf::Texture txt;
    int i = 0;

   
    
    encounters.push_back(std::vector<Enemy>(0));
    txt.loadFromFile("Texturka_enemy_2.png");
    encounters[i].push_back(Enemy(txt, 3, 15));
    txt.loadFromFile("Texturka_enemy_2.png");
    encounters[i].push_back(Enemy(txt, 3, 15));
    txt.loadFromFile("Texturka_enemy_2.png");
    encounters[i].push_back(Enemy(txt, 3, 15));

    txt.loadFromFile("Texturka_enemy_3.png");
    encounters[i].push_back(Enemy(txt, 0, 25));
    txt.loadFromFile("Texturka_enemy_3.png");
    encounters[i].push_back(Enemy(txt, 0, 25));
    txt.loadFromFile("Texturka_enemy_3.png");
    encounters[i].push_back(Enemy(txt, 0, 25));

    txt.loadFromFile("Texturka_enemy_4.png");
    encounters[i].push_back(Enemy(txt, 1, 30));
    txt.loadFromFile("Texturka_enemy_4.png");
    encounters[i].push_back(Enemy(txt, 1, 30));
    txt.loadFromFile("Texturka_enemy_4.png");
    encounters[i].push_back(Enemy(txt, 1, 30));

    txt.loadFromFile("Texturka_enemy_1.png");
    encounters[i].push_back(Enemy(txt, 2, 40));

    txt.loadFromFile("Drakonchik.png");
    encounters[i].push_back(Enemy(txt, 2, 60));

    txt.loadFromFile("BB_Texturka.png");
    encounters[i].push_back(Enemy(txt, 2, 100));


    /*int i = 0;
    encounters.push_back(std::vector<Enemy>(0));
    for (int j = 0; j < 4; j++) {
        encounters[i].push_back(Enemy(txt, i, 30));
    }
    txt.loadFromFile("Dragon_hz.png");
    encounters[i].push_back(Enemy(txt, 1, 60));
    

    i++;
    txt.loadFromFile("Texturka_enemy_3.png");
    encounters.push_back(std::vector<Enemy>(0));
    for (int j = 0; j < 4; j++) {
        encounters[i].push_back(Enemy(txt, i, 60));
    }
    txt.loadFromFile("Texturka_enemy_1.png");
    encounters[i].push_back(Enemy(txt, 1, 120));

    i++;
    txt.loadFromFile("Texturka_enemy_4.png");
    encounters.push_back(std::vector<Enemy>(0));
    for (int j = 0; j < 4; j++) {
        encounters[i].push_back(Enemy(txt, i, 60));
    }
    txt.loadFromFile("Texturka_enemy_1.png");
    encounters[i].push_back(Enemy(txt, 1, 120));*/
    
}

void Frontend::Init(sf::Font& font) {
    if (!font.loadFromFile("MGS2MENU.TTF")) {
        exit(0);
    }
}