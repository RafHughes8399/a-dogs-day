#include "items.h"
#include "config/hud_config.h"
#include <algorithm>
#include <array>
#include <cmath>

size_t items::food_item::get_id(){
    return item_id_;
}
std::uint8_t items::food_item::get_count() const{
    return count_;
}
void items::food_item::adjust_count(size_t delta){
    count_ += delta;
}

const std::string& items::item_definition::get_name() const{
    return name_;
}
int items::item_definition::get_price() const{
    return price_;
}
Vector2 items::item_definition::get_size() const{
    return size_;
}
size_t items::item_definition::get_category() const{
    return category_;
}
bool items::item_encyclopedia::has_definition(const item_ref& ref) const{
    return ref.get_category() < catalogues_.size() and ref.get_id() < catalogues_[ref.get_category()].size();
}
const items::item_definition& items::item_encyclopedia::definition_of(const item_ref& ref) const{
    return definition_of(ref.get_category(), ref.get_id());
}
const items::item_definition& items::item_encyclopedia::definition_of(size_t category, size_t id) const{
    return catalogues_.at(category).at(id);
}
std::array<std::vector<items::item_definition>, entity_config::item_categories_size> items::item_encyclopedia::build_catalogues(){
    std::array<std::vector<item_definition>, entity_config::item_categories_size> catalogues;
    catalogues[entity_config::decoration_category] = build_decoration_definitions();
    catalogues[entity_config::station_category] = build_station_definitions();
    return catalogues;
}

std::vector<items::item_definition> items::item_encyclopedia::build_decoration_definitions(){
    return std::vector<item_definition>{
        item_definition("Test Decoration", 10, entity_config::test_decoration_frame, entity_config::item_categories::decoration_category),
        item_definition("Bone Temple", 10, entity_config::bone_temple_frame, entity_config::item_categories::decoration_category),
        item_definition("Bottlebrush Tree", 10, entity_config::bottlebrush_tree_frame, entity_config::item_categories::decoration_category),
        item_definition("Brother May I Have Some Oats", 10, entity_config::brother_may_i_have_some_oats_frame, entity_config::item_categories::decoration_category),
        item_definition("Cherry Tomatoes", 10, entity_config::cherry_tomatoes_frame, entity_config::item_categories::decoration_category),
        item_definition("Conversation Pit", 10, entity_config::conversation_pit_frame, entity_config::item_categories::decoration_category),
        item_definition("Daft Pug", 10, entity_config::daft_pug_frame, entity_config::item_categories::decoration_category),
        item_definition("Dog Balloons", 10, entity_config::dog_balloons_frame, entity_config::item_categories::decoration_category),
        item_definition("One Dog Goes This Way", 10, entity_config::dog_painting_frame, entity_config::item_categories::decoration_category),
        item_definition("Doggie Bags", 10, entity_config::doggie_bags_frame, entity_config::item_categories::decoration_category),
        item_definition("Eldritch Mushrooms", 10, entity_config::eldritch_mushrooms_frame, entity_config::item_categories::decoration_category),
        item_definition("Ficus Lytra", 10, entity_config::ficus_lytra_frame, entity_config::item_categories::decoration_category),
        item_definition("Fire Hydrant A", 10, entity_config::fire_hydrant_a_frame, entity_config::item_categories::decoration_category),
        item_definition("Fire Hydrant B", 10, entity_config::fire_hydrant_b_frame, entity_config::item_categories::decoration_category),
        item_definition("Fire Hydrant C", 10, entity_config::fire_hydrant_c_frame, entity_config::item_categories::decoration_category),
        item_definition("Frangipani", 10, entity_config::frangipani_frame, entity_config::item_categories::decoration_category),
        item_definition("Galahs", 10, entity_config::galahs_frame, entity_config::item_categories::decoration_category),
        item_definition("Gargoyle Void", 10, entity_config::gargoyle_decoration_frame, entity_config::item_categories::decoration_category),
        item_definition("George Arr Arr Martin", 10, entity_config::george_arr_arr_martin_frame, entity_config::item_categories::decoration_category),
        item_definition("Husky Choir", 10, entity_config::husky_choir_frame, entity_config::item_categories::decoration_category),
        item_definition("Koi Pond", 10, entity_config::koi_pond_frame, entity_config::item_categories::decoration_category),
        item_definition("Lady And The Tramp", 10, entity_config::lady_and_the_tramp_frame, entity_config::item_categories::decoration_category),
        item_definition("Le Poisson Steve", 10, entity_config::le_poisson_steve_frame, entity_config::item_categories::decoration_category),
        item_definition("Monsterra", 10, entity_config::monsterra_frame, entity_config::item_categories::decoration_category),
        item_definition("Pavlov", 10, entity_config::pavlov_frame, entity_config::item_categories::decoration_category),
        item_definition("Pisa Dogs", 10, entity_config::pisa_dogs_frame, entity_config::item_categories::decoration_category),
        item_definition("Dog Poker", 10, entity_config::poker_table_frame, entity_config::item_categories::decoration_category),
        item_definition("Polish Cow", 10, entity_config::polish_cow_frame, entity_config::item_categories::decoration_category),
        item_definition("Remy Skating", 10, entity_config::remy_skating_frame, entity_config::item_categories::decoration_category),
        item_definition("Straw Cerberus", 10, entity_config::straw_cerberus_frame, entity_config::item_categories::decoration_category),
        item_definition("The Bone Throne", 10, entity_config::the_bone_throne_frame, entity_config::item_categories::decoration_category),
        item_definition("The Pawdcast", 10, entity_config::the_pawdcast_frame, entity_config::item_categories::decoration_category),
        item_definition("Thinking Cat Statue", 10, entity_config::thinking_cat_statue_frame, entity_config::item_categories::decoration_category),
        item_definition("This Is Fine Dog", 10, entity_config::this_is_fine_dog_frame, entity_config::item_categories::decoration_category),
        item_definition("Tony And Joe", 10, entity_config::tony_and_joe_frame, entity_config::item_categories::decoration_category)
    };
}
std::vector<items::item_definition> items::item_encyclopedia::build_station_definitions(){
    const Vector2 footprint{entity_config::station_width, entity_config::station_height};
    const auto category = entity_config::item_categories::station_category;
    return std::vector<item_definition>{
        item_definition("Bush", 10, footprint, category),
        item_definition("Chopping Board", 10, footprint, category),
        item_definition("Dining Table", 10, footprint, category),
        item_definition("Espresso Station", 10, footprint, category),
        item_definition("Mini Fridge", 10, footprint, category),
        item_definition("Oven", 10, footprint, category),
        item_definition("Schmoov Brown Table", 10, entity_config::schmoov_brown_table_frame, category),
        item_definition("Schmoov Cream Table", 10, entity_config::schmoov_cream_table_frame, category),
        item_definition("Schmoov Green Table", 10, entity_config::schmoov_green_table_frame, category),
        item_definition("Schmoov Pink Table", 10, entity_config::schmoov_pink_table_frame, category),
        item_definition("Schmoov Red Table", 10, entity_config::schmoov_red_table_frame, category),
        item_definition("Schmoov Yellow Table", 10, entity_config::schmoov_yellow_table_frame, category),
        item_definition("Steel Food Counter", 10, entity_config::steel_food_counter_frame, category),
        item_definition("Stove", 10, footprint, category),
        item_definition("Test Table", 10, footprint, category),
        item_definition("Tiled Table", 10, footprint, category),
        item_definition("Blue Tiled Table", 10, footprint, category),
        item_definition("Green Tiled Table", 10, footprint, category),
        item_definition("Orange Tiled Table", 10, footprint, category),
        item_definition("Red Tiled Table", 10, footprint, category),
        item_definition("Wooden Food Counter", 10, footprint, category)
    };
}
items::item_ref items::item_ref::unpack(size_t packed){
    return item_ref(packed >> id_bits, packed & ((static_cast<size_t>(1) << id_bits) - 1));
}
size_t items::item_ref::get_category() const{
    return category_;
}
size_t items::item_ref::get_id() const{
    return id_;
}
size_t items::item_ref::pack() const{
    return (category_ << id_bits) | id_;
}
float items::inventory_layout::get_scale() const{
    return scale_;
}
Vector2 items::inventory_layout::get_size() const{
    return size_;
}
items::inventory_layout items::inventory_layout_of(const item_ref& ref){
    auto size = item_encyclopedia::get_instance().definition_of(ref).get_size();
    auto dominant = std::max(size.x, size.y);
    auto t = std::clamp((dominant - hud_config::inventory_scale_threshold)
        / (hud_config::inventory_scale_reference - hud_config::inventory_scale_threshold), 0.0f, 1.0f);
    auto eased = t * t * (3.0f - 2.0f * t);
    auto scale = dominant <= hud_config::inventory_scale_threshold ? 1.0f
        : std::lerp(hud_config::inventory_scale_max, hud_config::inventory_scale_min, eased);
    return inventory_layout(Vector2{size.x * scale, size.y * scale}, scale);
}
