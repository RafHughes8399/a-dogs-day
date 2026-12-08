#include "component.h"

bool components::hidden_component::is_hidden() const{
    return hidden_;
}
void components::hidden_component::show(){
    hidden_ = false;
}
void components::hidden_component::hide(){
    hidden_ = true;
}
