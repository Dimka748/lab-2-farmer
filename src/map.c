#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <Windows.h>
#include <string.h>
#include "map.h"
#include "entity.h"

void clear_screen() { system("cls"); }

char** create_map(int height, int width) {
    char **map = (char**)malloc(height * sizeof(char*));
    if (map == NULL) return NULL;
    for (int i = 0; i < height; i++) {
        map[i] = (char*)malloc(width * sizeof(char));
        if (map[i] == NULL) return NULL;
    }
    return map;
}

void free_map(GameMap *map) {
    if (map == NULL || map->grid == NULL) return;
    for (int i = 0; i < map->height; i++) free(map->grid[i]);
    free(map->grid);
    map->grid = NULL;
    printf("Память карты освобождена.\n");
}

void generate_map(GameMap *map, int d_x, int d_y) {
    int t_chance = TREE_CHANCE;
    int s_chance = STONE_CHANCE;
    
    if (map->biome == BIOME_SWAMP) t_chance = 35;
    else if (map->biome == BIOME_RUINS) s_chance = 35;
    else if (map->biome == BIOME_CRYSTAL) { t_chance = 5; s_chance = 5; }

    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            if (y == 0 || y == map->height - 1 || x == 0 || x == map->width - 1) {
                map->grid[y][x] = '#';
            } else {
                int r = rand() % 100;
                if (r < t_chance) map->grid[y][x] = 'T';
                else if (r < t_chance + s_chance) map->grid[y][x] = 'R';
                else if (r < t_chance + s_chance + RUNE_CHANCE) map->grid[y][x] = '^';
                else map->grid[y][x] = '.';
            }
        }
    }
    
    int monsters = 2 + rand() % 3;
    for (int i = 0; i < monsters; i++) {
        int mx = rand() % (map->width - 2) + 1;
        int my = rand() % (map->height - 2) + 1;
        if (map->grid[my][mx] == '.') map->grid[my][mx] = 'M';
    }
    int heals = 1 + rand() % 2;
    for (int i = 0; i < heals; i++) {
        int hx = rand() % (map->width - 2) + 1;
        int hy = rand() % (map->height - 2) + 1;
        if (map->grid[hy][hx] == '.') map->grid[hy][hx] = '+';
    }

    map->grid[d_y][d_x] = 'D';
    int found = 0, ux, uy, attempts = 0;
    while (!found && attempts < 1000) {
        ux = rand() % (map->width - 2) + 1;
        uy = rand() % (map->height - 2) + 1;
        if (map->grid[uy][ux] == '.') found = 1;
        attempts++;
    }
    map->grid[uy][ux] = 'U';
}

void draw_map(GameMap *map, Player *p, int *day, int *hour, int hero_x, int hero_y) {
    clear_screen();
    printf("HP: %d/%d | Stamina: %d/%d | Gold: %d | Этаж: %d | Время: %d:00\n", 
           p->hp, p->max_hp, p->stamina, p->max_stamina, p->gold, map->current_floor, *hour);
           
    const char* biome_names[] = {"Редколесье", "Топь", "Каменные руины", "Кристальная пещера"};
    printf("Локация: %s", biome_names[map->biome]);
    if (map->is_mapped) printf(" \033[32m[КАРТА ЗАРИСОВАНА]\033[0m");
    if (p->bleed_turns > 0) printf(" \033[31m[КРОВОПУСКАНИЕ %d]\033[0m", p->bleed_turns);
    if (p->is_stunned) printf(" \033[31m[ОГЛУШЕН]\033[0m");
    printf("\n\n");

    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            char cell = map->grid[y][x];
            if (cell == '#') printf("\033[90m# \033[0m");
            else if (cell == 'T') printf("\033[32mT \033[0m");
            else if (cell == 'R') printf("\033[37mR \033[0m");
            else if (cell == 'U') printf("\033[36mU \033[0m"); 
            else if (cell == 'D') printf("\033[36mD \033[0m"); 
            else if (cell == '^') printf("\033[35m^ \033[0m"); 
            else if (cell == 'M') printf("\033[31mM \033[0m");
            else if (cell == '+') printf("\033[32m+ \033[0m");
            else if (cell == '@') printf("\033[33m@ \033[0m");
            else printf(". ");
        }
        printf("\n");
    }
}

void start_adventure(Player *player, int *day, int *hour) {
    if (player->stamina <= 0) {
        printf("\033[31mУ вас нет сил! Идите спать.\033[0m\n");
        return;
    }

    time_t session_start = time(NULL);

    GameMap map;
    map.current_floor = 1;
    map.is_mapped = 0;
    map.biome = rand() % 4;

    map.height = MAP_MIN_SIZE + rand() % (MAP_MAX_SIZE - MAP_MIN_SIZE + 1);
    map.width = MAP_MIN_SIZE + rand() % (MAP_MAX_SIZE - MAP_MIN_SIZE + 1);
    map.grid = create_map(map.height, map.width);
    
    if (map.grid == NULL) return;

    int d_x = map.width / 2, d_y = map.height / 2;
    generate_map(&map, d_x, d_y);

    int entity_count = 0;
    Entity *entities = generate_entities(&map, &entity_count);
    
    int hero_x = d_x, hero_y = d_y;
    if (map.grid[d_y][d_x + 1] == '.') hero_x = d_x + 1;
    else if (map.grid[d_y][d_x - 1] == '.') hero_x = d_x - 1;
    else if (map.grid[d_y + 1][d_x] == '.') hero_y = d_y + 1;
    else if (map.grid[d_y - 1][d_x] == '.') hero_y = d_y - 1;
    
    map.grid[hero_y][hero_x] = '@';

    time_t floor_start = time(NULL);

    while (1) {
        if (player->is_stunned) {
            draw_map(&map, player, day, hour, hero_x, hero_y);
            printf("\n\033[31mВы оглушены и пропускаете ход!\033[0m\n");
            player->is_stunned = 0;
            if (player->bleed_turns > 0) {
                player->hp -= player->bleed_damage;
                player->bleed_turns--;
                printf("\033[31mКровопускание: -%d HP\033[0m\n", player->bleed_damage);
            }
            if (player->hp <= 0) {
                printf("\033[31mВы погибли от потери крови!\033[0m\n");
                player->gold /= 2;
                getchar();
                break;
            }
            printf("Нажмите Enter..."); getchar();
            continue;
        }

        draw_map(&map, player, day, hour, hero_x, hero_y);
        printf("\nW/A/S/D - шаг | M - зарисовать (5 стамины) | Q - выход (только на D).\nВаш ход: ");
        
        char input = getchar();
        int ch; while ((ch = getchar()) != '\n' && ch != EOF);

        if (input == 'm' || input == 'M') {
            if (map.is_mapped) {
                printf("Этот этаж уже зарисован!\n");
            } else if (player->stamina < 5) {
                printf("Не хватает стамины для картографии (нужно 5)!\n");
            } else {
                player->stamina -= 5;
                map.is_mapped = 1;
                printf("\033[32mВы потратили 5 стамины и зарисовали карту!\033[0m\n");
            }
            printf("Нажмите Enter..."); getchar();
            continue;
        }

        if (input == 'q' || input == 'Q') {
            if (hero_x == d_x && hero_y == d_y) {
                printf("Вы сбежали из подземелья!\n");
                if (map.is_mapped) {
                    player->maps_count++;
                    printf("Вы забрали зарисованную карту с собой.\n");
                }
                break;
            } else {
                printf("Выход только на лестнице D!\n"); getchar();
                continue;
            }
        }

        if (input >= 'A' && input <= 'Z') input += 32;
        int new_x = hero_x, new_y = hero_y;
        if (input == 'w') new_y--;
        else if (input == 's') new_y++;
        else if (input == 'a') new_x--;
        else if (input == 'd') new_x++;
        else continue;

        char target = map.grid[new_y][new_x];
        if (target == '#') {
            printf("Препятствие!\n"); getchar();
            continue;
        }

        char event_msg[256] = "";
        int res_count = 0, mon_count = 0;
        int entity_alive_here = 0;
        for (int i = 0; i < entity_count; i++) {
            if (entities[i].is_alive && entities[i].x == new_x && entities[i].y == new_y) {
                interact_with_entity(player, &entities[i], &map, event_msg, &res_count, &mon_count);
                entity_alive_here = entities[i].is_alive;
                break;
            }
        }
        if (strlen(event_msg) > 0) {
            printf("\n%s\n", event_msg);
            printf("Нажмите Enter..."); getchar();
        }

        if (entity_alive_here) {
            printf("Сущность жива, вы не можете пройти!\n");
            getchar();
            continue;
        }

        int stamina_cost = (map.biome == BIOME_SWAMP) ? 2 : 1;
        player->stamina -= stamina_cost;
        
        if (player->stamina <= 0) {
            player->stamina = 0;
            printf("\033[31mВы упали без сил! Эвакуация... Забрали половину золота.\033[0m\n");
            player->gold /= 2;
            getchar();
            break;
        }

        if (hero_x == d_x && hero_y == d_y) map.grid[hero_y][hero_x] = 'D'; 
        else map.grid[hero_y][hero_x] = '.';

        if (player->bleed_turns > 0) {
            player->hp -= player->bleed_damage;
            player->bleed_turns--;
            printf("\033[31mКровопускание: -%d HP (осталось %d ходов)\033[0m\n", 
                   player->bleed_damage, player->bleed_turns);
            if (player->hp <= 0) {
                printf("\033[31mВы истекли кровью! Эвакуация...\033[0m\n");
                player->gold /= 2;
                getchar();
                break;
            }
        }

        if (target == '^') {
            map.grid[new_y][new_x] = '.';
            int tx, ty, found = 0;
            while(!found) {
                tx = rand() % (map.width - 2) + 1;
                ty = rand() % (map.height - 2) + 1;
                if (map.grid[ty][tx] == '.') found = 1;
            }
            hero_x = tx; hero_y = ty;
            map.grid[hero_y][hero_x] = '@';
        } 
        else if (target == 'U') {
            long elapsed = (long)(time(NULL) - floor_start);
            if (player->stats.min_floor_time == 0 || elapsed < player->stats.min_floor_time) {
                player->stats.min_floor_time = (int)elapsed;
            }
            if (map.current_floor > player->stats.max_floor) {
                player->stats.max_floor = map.current_floor;
            }
            floor_start = time(NULL);

            int reward = GOLD_MULTIPLIER * map.current_floor;
            if (map.biome == BIOME_CRYSTAL) reward *= 3;
            else if (map.biome == BIOME_RUINS) reward *= 2;
            player->gold += reward;
            
            if (map.is_mapped) {
                player->maps_count++;
                printf("Карта этажа сохранена!\n");
            }

            map.current_floor++;
            map.is_mapped = 0;
            map.biome = rand() % 4;
            
            *hour += 1;
            player->stamina -= 5;
            
            if (player->stamina <= 0) {
                printf("\033[31mВы обессилели при переходе! Вас эвакуировали.\033[0m\n");
                player->gold /= 2;
                break;
            }

            d_x = new_x; d_y = new_y;
            generate_map(&map, d_x, d_y);
            hero_x = new_x; hero_y = new_y;
            map.grid[hero_y][hero_x] = '@';
            printf("Этаж %d. Награда: %d золота.\n", map.current_floor, reward);
            getchar();
            check_achievements(player);
        } else {
            hero_x = new_x; hero_y = new_y;
            map.grid[hero_y][hero_x] = '@';
        }

        player->stats.steps++;
        check_achievements(player);
        update_entities_effects(entities, entity_count);
    }
    
    player->stats.total_time += (long)(time(NULL) - session_start);
    free_entities(entities);
    free_map(&map);
}

void sell_maps(Player *player) {
    if (player == NULL) {
        printf("Сначала создайте персонажа!\n");
        return;
    }
    if (player->maps_count == 0) {
        printf("У вас нет зарисованных карт для продажи.\n");
        return;
    }
    int price = 50;
    int total = player->maps_count * price;
    printf("Вы продали %d карт по %d золота. Получено %d золота!\n", player->maps_count, price, total);
    player->gold += total;
    player->maps_count = 0;
}