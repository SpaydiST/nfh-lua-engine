#pragma once
#include <cstdint>
#include <cstddef>

// Native Room's authored neighbor list: FUN_00435e80 / FUN_00435f30.
// Borrowed names stay valid while the caller holds its owned Room reference.
namespace RoomNeighbors {
struct Connection {
    void *vtable,*name,*doorIn,*doorOut;
    int cost,refs;
};
struct Node {
    Node *next,*previous;
    Connection* connection;
};
static_assert(sizeof(Node)==0xc,"verified x86 room list layout");
static_assert(sizeof(Connection)==0x18,"verified x86 neighbor layout");
struct Room {
    uint8_t prefix[0xc];
    Node* head;
    uint32_t count;
};
static_assert(offsetof(Room,head)==0xc,"verified room neighbor list offset");
template<class Visitor> bool visitConnections(void* room,Visitor visitor) {
    if(!room)return false;
    const auto* data=static_cast<const Room*>(room);
    Node* head=data->head;
    if(!head||data->count>20000)return false;
    Node* node=head->next;
    Node* previous=head;
    uint32_t seen=0;
    while(node!=head&&seen<data->count) {
        if(!node||node->previous!=previous||!node->connection||!node->connection->name)return false;
        visitor(node->connection);++seen;
        previous=node;node=node->next;
    }
    return node==head&&seen==data->count&&head->previous==previous;
}
template<class Visitor> bool visit(void* room,Visitor visitor) {
    return visitConnections(room,[&](Connection* connection){visitor(connection->name);});
}
}
