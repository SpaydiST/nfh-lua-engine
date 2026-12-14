#define LAYERS99_TEST
#include "Layers99.cpp"

#include <array>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <memory>
#include <unordered_map>
#include <unordered_set>

using namespace Layers99;

static int checks;
static int nativeAllocations;
static int nativeFrees;
static int unknownFrees;
static std::unordered_set<void*> liveNativeAllocations;
static std::unordered_map<void*, struct FakeObject*> objectsByName;
static BYTE* imageBase;

extern "C" {
volatile DWORD g_seenPoint = 0;
}

static void check(bool condition, const char* message) {
    ++checks;
    if (!condition) {
        std::cerr << "FAIL: " << message << "\n";
        std::exit(1);
    }
}

static void* __cdecl fixtureNew(size_t size) {
    void* memory = std::calloc(1, size ? size : 1);
    if (memory) {
        ++nativeAllocations;
        liveNativeAllocations.insert(memory);
    }
    return memory;
}

static void __cdecl fixtureFree(void* memory) {
    if (!memory) return;
    auto found = liveNativeAllocations.find(memory);
    if (found == liveNativeAllocations.end()) {
        ++unknownFrees;
        return;
    }
    liveNativeAllocations.erase(found);
    ++nativeFrees;
    std::free(memory);
}

struct FakeObject {
    virtual ULONG AddRef() {
        ++addCalls;
        return static_cast<ULONG>(InterlockedIncrement(&references));
    }
    virtual ULONG Release() {
        ++releaseCalls;
        return static_cast<ULONG>(InterlockedDecrement(&references));
    }

    volatile LONG references = 1;
    LONG addCalls = 0;
    LONG releaseCalls = 0;
    BYTE padding[32]{};
    void* selected = nullptr;
    LONG isHit = 0;
};

struct FakeSelection {
    virtual ULONG AddRef() {
        ++addCalls;
        return static_cast<ULONG>(InterlockedIncrement(&references));
    }
    virtual ULONG Release() {
        ++releaseCalls;
        return static_cast<ULONG>(InterlockedDecrement(&references));
    }

    volatile LONG references = 1;
    LONG addCalls = 0;
    LONG releaseCalls = 0;
};

static void** __stdcall fixtureLookup(void*, void** output, void* name) {
    const auto found = objectsByName.find(name);
    *output = found == objectsByName.end() ? nullptr : found->second;
    if (*output) static_cast<FakeObject*>(*output)->AddRef();
    return output;
}

static __declspec(naked) void __cdecl fixturePosition() {
    __asm { ret }
}

static __declspec(naked) void __cdecl fixtureParent() {
    __asm { ret 4 }
}

static __declspec(naked) void __cdecl fixtureHit() {
    __asm {
        mov dword ptr [g_seenPoint], eax
        mov eax, dword ptr [esi+52]
        test eax, eax
        setne al
        ret
    }
}

static void jump(BYTE* at, void* target) {
    at[0] = 0xe9;
    const DWORD displacement = static_cast<DWORD>(
        reinterpret_cast<uintptr_t>(target) - reinterpret_cast<uintptr_t>(at) - 5);
    memcpy(at + 1, &displacement, sizeof(displacement));
}

static void selectBuild(DWORD sizeOfImage);
static std::vector<BYTE> readFile(const wchar_t* path) {
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    check(file != INVALID_HANDLE_VALUE, "open source GFXEngine.dll as data");
    LARGE_INTEGER length{};
    check(GetFileSizeEx(file, &length) != FALSE && length.QuadPart > 0 &&
              length.QuadPart <= 128ll * 1024ll * 1024ll,
          "source PE size is bounded");
    std::vector<BYTE> bytes(static_cast<size_t>(length.QuadPart));
    DWORD read = 0;
    const BOOL ok = ReadFile(file, bytes.data(), static_cast<DWORD>(bytes.size()), &read, nullptr);
    CloseHandle(file);
    check(ok != FALSE && read == bytes.size(), "read full source PE");
    return bytes;
}

static BYTE* mapImage(const wchar_t* path) {
    const std::vector<BYTE> bytes = readFile(path);
    check(bytes.size() >= sizeof(IMAGE_DOS_HEADER), "DOS header present");
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(bytes.data());
    check(dos->e_magic == IMAGE_DOS_SIGNATURE && dos->e_lfanew > 0,
          "valid DOS header");
    check(static_cast<size_t>(dos->e_lfanew) + sizeof(IMAGE_NT_HEADERS32) <= bytes.size(),
          "NT header fits in PE file");
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(bytes.data() + dos->e_lfanew);
    check(nt->Signature == IMAGE_NT_SIGNATURE && nt->FileHeader.Machine == IMAGE_FILE_MACHINE_I386 &&
              nt->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC,
          "source image is 32-bit PE");
    selectBuild(nt->OptionalHeader.SizeOfImage);
    check(nt->OptionalHeader.ImageBase == 0x10000000 && (nt->OptionalHeader.SizeOfImage == 0xf1000 || nt->OptionalHeader.SizeOfImage == 0xe9000),
          "source image matches inspected GFXEngine build");
    check(nt->OptionalHeader.AddressOfEntryPoint != 0, "source PE has an entry point we will not call");

    auto* image = static_cast<BYTE*>(VirtualAlloc(nullptr, nt->OptionalHeader.SizeOfImage,
        MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE));
    check(image != nullptr, "allocate isolated executable image buffer");
    check(nt->OptionalHeader.SizeOfHeaders <= bytes.size(), "PE headers fit in file");
    memcpy(image, bytes.data(), nt->OptionalHeader.SizeOfHeaders);

    const auto* sections = IMAGE_FIRST_SECTION(nt);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
        const auto& section = sections[i];
        check(static_cast<unsigned long long>(section.PointerToRawData) + section.SizeOfRawData <= bytes.size(),
              "section raw data fits in file");
        check(static_cast<unsigned long long>(section.VirtualAddress) + section.SizeOfRawData <= nt->OptionalHeader.SizeOfImage,
              "section fits in isolated image");
        memcpy(image + section.VirtualAddress, bytes.data() + section.PointerToRawData, section.SizeOfRawData);
    }

    const auto& reloc = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    check(reloc.VirtualAddress != 0 && reloc.Size != 0 &&
              static_cast<unsigned long long>(reloc.VirtualAddress) + reloc.Size <= nt->OptionalHeader.SizeOfImage,
          "normal PE relocation directory is present");
    const DWORD delta = static_cast<DWORD>(reinterpret_cast<uintptr_t>(image) - nt->OptionalHeader.ImageBase);
    DWORD offset = 0;
    int highLowRelocations = 0;
    while (offset < reloc.Size) {
        check(reloc.Size - offset >= sizeof(IMAGE_BASE_RELOCATION), "relocation block header fits");
        auto* block = reinterpret_cast<IMAGE_BASE_RELOCATION*>(image + reloc.VirtualAddress + offset);
        check(block->SizeOfBlock >= sizeof(IMAGE_BASE_RELOCATION) && block->SizeOfBlock <= reloc.Size - offset,
              "relocation block size is valid");
        const DWORD entryCount = (block->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);
        auto* entries = reinterpret_cast<WORD*>(block + 1);
        for (DWORD i = 0; i < entryCount; ++i) {
            const WORD type = entries[i] >> 12;
            if (type == IMAGE_REL_BASED_HIGHLOW) {
                const DWORD rva = block->VirtualAddress + (entries[i] & 0x0fff);
                check(rva + sizeof(DWORD) <= nt->OptionalHeader.SizeOfImage, "HIGHLOW relocation fits image");
                *reinterpret_cast<DWORD*>(image + rva) += delta;
                ++highLowRelocations;
            } else {
                check(type == IMAGE_REL_BASED_ABSOLUTE, "only standard x86 relocation types appear");
            }
        }
        offset += block->SizeOfBlock;
    }
    check(highLowRelocations > 30000, "large normal GFX relocation table applied");
    std::cout << "mapped GFXEngine.dll: imagebase=" << std::hex << reinterpret_cast<uintptr_t>(image)
              << " HIGHLOW relocations=" << std::dec << highLowRelocations << "\n";
    return image;
}

static std::vector<DWORD> hookSlots, hookTargets;
static DWORD tCtor, tDtor, tNew, tFree, tPos, tParent;
static void selectBuild(DWORD sizeOfImage) {
    if (sizeOfImage == 0xe9000) {
        A = &addr84; tCtor = 0x265d0; tDtor = 0x265f0; tNew = 0x47ef0; tFree = 0x48306; tPos = 0x29fb0; tParent = 0x2a080;
    } else {
        A = &addr78; tCtor = 0x266a0; tDtor = 0x266c0; tNew = 0x4ef40; tFree = 0x4f356; tPos = 0x299b0; tParent = 0x29a80;
    }
    const DWORD target[] = {A->update, A->hit, A->clear, A->release, A->move, A->remove, A->create};
    // Same slot order as the original table: hit, clear, release, move, remove, create.
    for (int kind : {KHit, KClear, KRelease, KMove, KRemove, KCreate})
        for (const auto& slot : A->slots)
            if (slot.kind == kind) { hookSlots.push_back(slot.slot); hookTargets.push_back(target[kind]); }
}

struct EngineStorage {
    alignas(16) BYTE bytes[0x200]{};
};

static void constructEngine(EngineStorage& storage) {
    memset(storage.bytes, 0, sizeof(storage.bytes));
    auto ctor = reinterpret_cast<void (__fastcall*)(void*)>(imageBase + tCtor);
    for (int i = 0; i < 5; ++i) ctor(&list(storage.bytes, i));
    static int managerToken;
    reinterpret_cast<void**>(storage.bytes)[1] = &managerToken;
}

static void destroyEngine(EngineStorage& storage) {
    auto dtor = reinterpret_cast<void (__fastcall*)(void*)>(imageBase + tDtor);
    for (int i = 0; i < 5; ++i) {
        check(list(storage.bytes, i).count == 0, "native list is empty before its destructor");
        dtor(&list(storage.bytes, i));
    }
}

static bool createNamed(EngineStorage& storage, void* name, int requested) {
    void* receiver[8]{};
    receiver[1] = storage.bytes;
    DWORD message[7]{};
    reinterpret_cast<void**>(message)[1] = name;
    message[4] = static_cast<DWORD>(requested);
    reinterpret_cast<BYTE*>(message)[0x14] = 1;
    return createHook(receiver, nullptr, message);
}

static bool createNativeDirect(EngineStorage& storage, void* name, int physicalLayer) {
    void* receiver[8]{};
    receiver[1] = storage.bytes;
    DWORD message[7]{};
    reinterpret_cast<void**>(message)[1] = name;
    message[4] = static_cast<DWORD>(physicalLayer);
    reinterpret_cast<BYTE*>(message)[0x14] = 1;
    return originalCreate(receiver, message);
}

static bool removeNamed(EngineStorage& storage, void* name) {
    void* receiver[8]{};
    receiver[1] = storage.bytes;
    DWORD message[2]{};
    reinterpret_cast<void**>(message)[1] = name;
    return removeHook(receiver, nullptr, message);
}

static void moveNamed(EngineStorage& storage, void* name, int requested) {
    moveHook(storage.bytes, nullptr, name, requested);
}

static std::vector<Node*> nodesFor(List& bucket, void* object) {
    std::vector<Node*> result;
    if (!bucket.head) return result;
    for (Node* node = bucket.head->next; node != bucket.head; node = node->next) {
        if (node->object == object) result.push_back(node);
    }
    return result;
}

static std::vector<void*> objectsIn(List& bucket) {
    std::vector<void*> result;
    for (Node* node = bucket.head->next; node != bucket.head; node = node->next) {
        result.push_back(node->object);
    }
    return result;
}

static void validateList(const List& bucket) {
    check(bucket.head != nullptr, "native list has sentinel");
    unsigned count = 0;
    Node* previous = bucket.head;
    for (Node* node = bucket.head->next; node != bucket.head; node = node->next) {
        check(node != nullptr && node->prev == previous && previous->next == node,
              "native list forward/back links agree");
        previous = node;
        ++count;
        check(count <= 256, "native list traversal remains circular and bounded");
    }
    check(bucket.head->prev == previous && previous->next == bucket.head,
          "native list tail links back to sentinel");
    check(bucket.count == count, "native list count matches node traversal");
}

static bool clearSawNoMetadata;
static int clearCalls;
static int releaseCalls;
static bool releaseSawMetadata;

static void __fastcall fixtureClear(void* engine, void*) {
    ++clearCalls;
    clearSawNoMetadata = stateFor(engine) == nullptr;
    for (int i = 0; i < 5; ++i) {
        List& bucket = list(engine, i);
        Node* node = bucket.head->next;
        while (node != bucket.head) {
            Node* next = node->next;
            node->prev->next = node->next;
            node->next->prev = node->prev;
            --bucket.count;
            if (node->object) {
                reinterpret_cast<Unary>((*static_cast<void***>(node->object))[1])(node->object);
            }
            fixtureFree(node);
            node = next;
        }
    }
}

static void __fastcall fixtureRelease(void* engine, void*) {
    ++releaseCalls;
    releaseSawMetadata = stateFor(engine) != nullptr;
}

static void clearWithFixture(EngineStorage& storage) {
    originalClear = reinterpret_cast<Unary>(&fixtureClear);
    clearHook(storage.bytes, nullptr);
    check(clearCalls > 0 && clearSawNoMetadata, "clear hook erases layer metadata before native clear callback");
    for (int i = 0; i < 5; ++i) validateList(list(storage.bytes, i));
}

static void testCreateHitRangeAndOrdering() {
    EngineStorage storage;
    constructEngine(storage);
    std::array<std::unique_ptr<FakeObject>, 100> objects;
    std::array<FakeSelection, 100> selections;

    for (int i = 0; i < 100; ++i) {
        const int logicalLayer = (i * 37) % 100;
        auto object = std::make_unique<FakeObject>();
        object->selected = &selections[logicalLayer];
        void* name = object.get();
        objectsByName[name] = object.get();
        objects[logicalLayer] = std::move(object);
        check(createNamed(storage, name, logicalLayer), "native create receiver accepts mapped object");
    }

    for (int i = 0; i < 5; ++i) validateList(list(storage.bytes, i));
    for (int i = 0; i < 4; ++i) {
        check(list(storage.bytes, i).count == 1, "native buckets zero through three retain their original layers");
        check(list(storage.bytes, i).head->next->object == objects[i].get(),
              "native buckets zero through three retain the correct object");
    }
    check(list(storage.bytes, 4).count == 96, "native bucket four owns layers four through ninety-nine");
    int expected = 4;
    for (Node* node = list(storage.bytes, 4).head->next; node != list(storage.bytes, 4).head; node = node->next) {
        check(layer(stateFor(storage.bytes), node) == expected, "bucket four is stable ascending logical-layer order");
        check(node->object == objects[expected].get(), "bucket four node matches its logical layer");
        check(objects[expected]->references == 2, "native create retains exactly one node reference");
        ++expected;
    }
    check(expected == 100, "all logical layers zero through ninety-nine were inserted");
    check(stateFor(storage.bytes) != nullptr && stateFor(storage.bytes)->entries.size() == 95,
          "only logical layers above four need metadata");

    for (auto& object : objects) object->isHit = 0;
    const void* point = reinterpret_cast<const void*>(0x12345678);
    void* selected = nullptr;
    objects[99]->isHit = 1;
    hitHook(storage.bytes, nullptr, &selected, point);
    check(selected == &selections[99], "hit selection checks the highest logical group first");
    check(g_seenPoint == reinterpret_cast<uintptr_t>(point), "native hit ABI receives point in EAX and object in ESI");
    check(selections[99].references == 2, "hit result receives one retained selection reference");
    selections[99].Release();

    objects[99]->isHit = 0;
    objects[70]->isHit = 1;
    selected = nullptr;
    hitHook(storage.bytes, nullptr, &selected, point);
    check(selected == &selections[70], "hit selection falls through an invisible higher object");
    selections[70].Release();

    auto duplicateA = std::make_unique<FakeObject>();
    auto duplicateB = std::make_unique<FakeObject>();
    FakeSelection duplicateSelectionA, duplicateSelectionB;
    duplicateA->selected = &duplicateSelectionA;
    duplicateB->selected = &duplicateSelectionB;
    objectsByName[duplicateA.get()] = duplicateA.get();
    objectsByName[duplicateB.get()] = duplicateB.get();
    check(createNamed(storage, duplicateA.get(), 60), "create first same-layer object");
    check(createNamed(storage, duplicateB.get(), 60), "create second same-layer object");
    for (auto& object : objects) object->isHit = 0;
    objects[60]->isHit = 1;
    duplicateA->isHit = 1;
    duplicateB->isHit = 1;
    selected = nullptr;
    hitHook(storage.bytes, nullptr, &selected, point);
    check(selected == &selections[60], "same-layer hit order preserves original insertion order");
    selections[60].Release();
    objects[60]->isHit = 0;
    selected = nullptr;
    hitHook(storage.bytes, nullptr, &selected, point);
    check(selected == &duplicateSelectionA, "same-layer selection advances in stable native order");
    duplicateSelectionA.Release();

    for (auto& object : objects) object->isHit = 0;
    duplicateA->isHit = 0;
    duplicateB->isHit = 0;
    selected = reinterpret_cast<void*>(1);
    hitHook(storage.bytes, nullptr, &selected, point);
    check(selected == nullptr, "invisible objects do not produce a hit result");

    void* missingName = reinterpret_cast<void*>(0x1234);
    const unsigned beforeMissing = list(storage.bytes, 4).count;
    check(createNamed(storage, missingName, 80), "native create remains successful when lookup misses");
    check(list(storage.bytes, 4).count == beforeMissing, "missing lookup creates no native node");

    clearWithFixture(storage);
    check(objects[99]->references == 1 && duplicateA->references == 1 && duplicateB->references == 1,
          "clear callback releases native node ownership");
    destroyEngine(storage);
}

static void testLateHookLegacyBucketFour() {
    EngineStorage storage;
    constructEngine(storage);
    auto legacy = std::make_unique<FakeObject>();
    auto high = std::make_unique<FakeObject>();
    auto hookedFour = std::make_unique<FakeObject>();
    FakeSelection legacySelection, highSelection, hookedFourSelection;
    legacy->selected = &legacySelection;
    high->selected = &highSelection;
    hookedFour->selected = &hookedFourSelection;
    objectsByName[legacy.get()] = legacy.get();
    objectsByName[high.get()] = high.get();
    objectsByName[hookedFour.get()] = hookedFour.get();

    check(createNativeDirect(storage, legacy.get(), 4), "create legacy node through original handler");
    check(stateFor(storage.bytes) == nullptr && list(storage.bytes, 4).count == 1,
          "pre-hook native bucket-four node has no logical-layer metadata");
    check(createNamed(storage, high.get(), 90), "create high logical layer after hook installation");
    check(createNamed(storage, hookedFour.get(), 4), "create hooked layer four after high layer");
    Node* legacyNode = list(storage.bytes, 4).head->next;
    check(layer(stateFor(storage.bytes), legacyNode) == 4,
          "pre-hook bucket-four nodes retain default logical layer four");
    Node* hookedFourNode = legacyNode->next;
    check(hookedFourNode->object == hookedFour.get() && layer(stateFor(storage.bytes), hookedFourNode) == 4,
          "hooked layer four follows legacy layer four in insertion order");
    check(hookedFourNode->next->object == high.get() && layer(stateFor(storage.bytes), hookedFourNode->next) == 90,
          "hooked layer four is spliced before the higher logical group");

    legacy->isHit = 1;
    high->isHit = 1;
    void* selected = nullptr;
    const void* point = reinterpret_cast<const void*>(0x23456789);
    hitHook(storage.bytes, nullptr, &selected, point);
    check(selected == &highSelection, "new high layer sorts above an existing bucket-four node");
    highSelection.Release();
    high->isHit = 0;
    selected = nullptr;
    hitHook(storage.bytes, nullptr, &selected, point);
    check(selected == &legacySelection, "legacy bucket-four node remains selectable at layer four");
    legacySelection.Release();
    legacy->isHit = 0;
    hookedFour->isHit = 1;
    selected = nullptr;
    hitHook(storage.bytes, nullptr, &selected, point);
    check(selected == &hookedFourSelection, "hooked layer four remains selectable after legacy peers");
    hookedFourSelection.Release();

    clearWithFixture(storage);
    check(legacy->references == 1 && high->references == 1 && hookedFour->references == 1,
          "clear releases pre-hook and post-hook native ownership");
    destroyEngine(storage);
}

static void testNativeHitParityZeroThroughFour() {
    EngineStorage storage;
    constructEngine(storage);
    std::array<std::unique_ptr<FakeObject>, 5> objects;
    std::array<FakeSelection, 5> selections;
    for (int i = 0; i < 5; ++i) {
        objects[i] = std::make_unique<FakeObject>();
        objects[i]->selected = &selections[i];
        objectsByName[objects[i].get()] = objects[i].get();
        check(createNativeDirect(storage, objects[i].get(), i), "create native hit parity fixture in bucket zero through four");
    }

    using NativeHit = void** (__thiscall*)(void*, void**, const void*);
    const auto nativeHit = reinterpret_cast<NativeHit>(imageBase + A->hit);
    for (unsigned pattern = 0; pattern < 32; ++pattern) {
        for (int i = 0; i < 5; ++i) objects[i]->isHit = (pattern & (1u << i)) ? 1 : 0;
        const int expectedLayer = (pattern & 0x1e) ?
            ((pattern & 0x10) ? 4 : (pattern & 0x08) ? 3 : (pattern & 0x04) ? 2 : 1) : -1;
        const void* point = reinterpret_cast<const void*>(0x34560000u + pattern * 4u);
        void* nativeOutput = reinterpret_cast<void*>(1);
        void** nativeResult = nativeHit(storage.bytes, &nativeOutput, point);
        check(nativeResult == &nativeOutput, "original native hit tester returns its output slot");
        check(g_seenPoint == reinterpret_cast<uintptr_t>(point), "original native hit tester passes point through EAX");

        void* hookOutput = reinterpret_cast<void*>(1);
        void** hookResult = hitHook(storage.bytes, nullptr, &hookOutput, point);
        check(hookResult == &hookOutput, "custom hit hook returns its output slot");
        check(g_seenPoint == reinterpret_cast<uintptr_t>(point), "custom hit hook preserves native EAX point ABI");
        void* expectedSelection = expectedLayer < 0 ? nullptr : &selections[expectedLayer];
        check(nativeOutput == expectedSelection && hookOutput == expectedSelection,
              "custom hit results match original native ordering for every zero-through-four hit pattern");
        if (nativeOutput) selections[expectedLayer].Release();
        if (hookOutput) selections[expectedLayer].Release();
        for (auto& selection : selections) {
            check(selection.references == 1, "native and hook hit references are balanced after the caller releases results");
        }
    }

    clearWithFixture(storage);
    for (auto& object : objects) check(object->references == 1, "hit parity cleanup releases native object ownership");
    destroyEngine(storage);
}

static void testNativeMoveParityAcrossBuckets() {
    const int moveOrder[] = {3, 0, 4, 1, 2};
    const int destinationByLayer[] = {4, 4, 2, 2, 4};
    std::array<std::vector<void*>, 5> expected;

    EngineStorage nativeStorage;
    constructEngine(nativeStorage);
    std::array<std::unique_ptr<FakeObject>, 5> nativeObjects;
    for (int i = 0; i < 5; ++i) {
        nativeObjects[i] = std::make_unique<FakeObject>();
        objectsByName[nativeObjects[i].get()] = nativeObjects[i].get();
        check(createNativeDirect(nativeStorage, nativeObjects[i].get(), i), "create baseline native move object in each bucket");
    }
    const int allocationsBeforeNativeMove = nativeAllocations;
    const int freesBeforeNativeMove = nativeFrees;
    using NativeMove = void (__thiscall*)(void*, void*, int);
    const auto nativeMove = reinterpret_cast<NativeMove>(imageBase + A->move);
    for (int sourceLayer : moveOrder) {
        nativeMove(nativeStorage.bytes, nativeObjects[sourceLayer].get(), destinationByLayer[sourceLayer]);
        expected[destinationByLayer[sourceLayer]].push_back(nativeObjects[sourceLayer].get());
    }
    check(nativeAllocations - allocationsBeforeNativeMove == 5 &&
              nativeFrees - freesBeforeNativeMove == 5,
          "original native move replaces each moved list node through fixture CRT");
    for (int i = 0; i < 5; ++i) {
        validateList(list(nativeStorage.bytes, i));
        check(objectsIn(list(nativeStorage.bytes, i)) == expected[i],
              "original native move preserves destination insertion order across buckets zero through four");
        for (auto& object : nativeObjects) check(object->references == 2,
              "original native move balances the node reference while replacing the node");
    }

    EngineStorage hookStorage;
    constructEngine(hookStorage);
    std::array<std::unique_ptr<FakeObject>, 5> hookObjects;
    std::array<std::vector<void*>, 5> hookExpected;
    for (int i = 0; i < 5; ++i) {
        hookObjects[i] = std::make_unique<FakeObject>();
        objectsByName[hookObjects[i].get()] = hookObjects[i].get();
        check(createNamed(hookStorage, hookObjects[i].get(), i), "create hook move object in each bucket");
    }
    const int allocationsBeforeHookMove = nativeAllocations;
    const int freesBeforeHookMove = nativeFrees;
    for (int sourceLayer : moveOrder) {
        moveNamed(hookStorage, hookObjects[sourceLayer].get(), destinationByLayer[sourceLayer]);
        hookExpected[destinationByLayer[sourceLayer]].push_back(hookObjects[sourceLayer].get());
    }
    check(nativeAllocations == allocationsBeforeHookMove && nativeFrees == freesBeforeHookMove,
          "custom move splices existing native nodes without CRT allocation churn");
    for (int i = 0; i < 5; ++i) {
        validateList(list(hookStorage.bytes, i));
        check(objectsIn(list(hookStorage.bytes, i)) == hookExpected[i] && hookExpected[i].size() == expected[i].size(),
              "custom move matches original native destination ordering across buckets zero through four");
        for (auto& object : hookObjects) check(object->references == 2,
              "custom move preserves native object references");
    }

    clearWithFixture(nativeStorage);
    clearWithFixture(hookStorage);
    for (auto& object : nativeObjects) check(object->references == 1, "native move parity cleanup releases ownership");
    for (auto& object : hookObjects) check(object->references == 1, "custom move parity cleanup releases ownership");
    destroyEngine(nativeStorage);
    destroyEngine(hookStorage);
}

static void testMoveDuplicateClampAndRemove() {
    EngineStorage storage;
    constructEngine(storage);
    auto duplicate = std::make_unique<FakeObject>();
    auto other = std::make_unique<FakeObject>();
    objectsByName[duplicate.get()] = duplicate.get();
    objectsByName[other.get()] = other.get();

    check(createNamed(storage, duplicate.get(), 20), "create duplicate object at logical layer twenty");
    check(createNamed(storage, duplicate.get(), 90), "create same object at logical layer ninety");
    check(createNamed(storage, other.get(), 70), "create independent object at logical layer seventy");
    check(duplicate->references == 3, "duplicate appearances each own one native reference");
    auto duplicateNodes = nodesFor(list(storage.bytes, 4), duplicate.get());
    check(duplicateNodes.size() == 2, "duplicate object is present twice in native bucket four");
    Node* lowNode = nullptr;
    Node* highNode = nullptr;
    for (Node* node : duplicateNodes) {
        if (layer(stateFor(storage.bytes), node) == 20) lowNode = node;
        if (layer(stateFor(storage.bytes), node) == 90) highNode = node;
    }
    check(lowNode && highNode, "duplicate nodes have separate logical-layer metadata");

    const LONG referencesBeforeMoves = duplicate->references;
    moveNamed(storage, duplicate.get(), 50);
    check(layer(stateFor(storage.bytes), highNode) == 50 &&
              layer(stateFor(storage.bytes), lowNode) == 20,
          "move chooses the highest logical matching node");
    check(duplicate->references == referencesBeforeMoves &&
              nodesFor(list(storage.bytes, 4), duplicate.get()).size() == 2,
          "high-to-middle move preserves node identity and object ownership");

    moveNamed(storage, duplicate.get(), 80);
    check(layer(stateFor(storage.bytes), highNode) == 80 &&
              layer(stateFor(storage.bytes), lowNode) == 20,
          "repeated duplicate move continues to choose the highest matching layer");
    moveNamed(storage, duplicate.get(), 2);
    check(list(storage.bytes, 2).count == 1 && list(storage.bytes, 4).count == 2,
          "high-to-low move updates native bucket counts");
    check(nodesFor(list(storage.bytes, 2), duplicate.get()).size() == 1 &&
              nodesFor(list(storage.bytes, 4), duplicate.get()).front() == lowNode,
          "moving the higher duplicate leaves the lower duplicate in place");
    check(duplicate->references == referencesBeforeMoves,
          "high-to-low move does not churn object references");

    moveNamed(storage, other.get(), -5);
    check(list(storage.bytes, 0).count == 1 && list(storage.bytes, 4).count == 1,
          "negative move layer clamps to zero");
    moveNamed(storage, other.get(), 1000);
    check(list(storage.bytes, 4).count == 2 && layer(stateFor(storage.bytes), list(storage.bytes, 4).head->prev) == 99,
          "oversized move layer clamps to ninety-nine");
    validateList(list(storage.bytes, 0));
    validateList(list(storage.bytes, 2));
    validateList(list(storage.bytes, 4));

    const unsigned beforeUnknownMove = list(storage.bytes, 4).count + list(storage.bytes, 2).count;
    moveNamed(storage, reinterpret_cast<void*>(0x5678), 33);
    check(list(storage.bytes, 4).count + list(storage.bytes, 2).count == beforeUnknownMove,
          "missing move lookup leaves every native node in place");

    check(removeNamed(storage, duplicate.get()), "native remove receiver reports success");
    check(nodesFor(list(storage.bytes, 2), duplicate.get()).empty() &&
              nodesFor(list(storage.bytes, 4), duplicate.get()).empty(),
          "native remove deletes every matching duplicate across layers");
    check(duplicate->references == 1, "native remove releases all duplicate node references");

    check(removeNamed(storage, reinterpret_cast<void*>(0x5678)), "missing remove remains successful");
    check(removeNamed(storage, other.get()), "native remove deletes moved object");
    check(other->references == 1 && list(storage.bytes, 0).count == 0 &&
              list(storage.bytes, 4).count == 0,
          "remove cleans low and high bucket ownership");
    for (int i = 0; i < 5; ++i) validateList(list(storage.bytes, i));

    clearWithFixture(storage);
    destroyEngine(storage);
}

static void testInvalidCreateLayersAndLifecycle() {
    EngineStorage invalidStorage;
    constructEngine(invalidStorage);
    auto below = std::make_unique<FakeObject>();
    auto above = std::make_unique<FakeObject>();
    objectsByName[below.get()] = below.get();
    objectsByName[above.get()] = above.get();
    check(createNamed(invalidStorage, below.get(), -10), "create accepts negative requested layer");
    check(createNamed(invalidStorage, above.get(), 1000), "create accepts oversized requested layer");
    check(list(invalidStorage.bytes, 0).count == 1 && list(invalidStorage.bytes, 4).count == 1,
          "create clamps invalid layers to physical zero and four");
    check(layer(stateFor(invalidStorage.bytes), list(invalidStorage.bytes, 4).head->next) == 99,
          "oversized logical layer is recorded as ninety-nine");
    clearWithFixture(invalidStorage);
    destroyEngine(invalidStorage);

    EngineStorage releaseStorage;
    constructEngine(releaseStorage);
    auto retained = std::make_unique<FakeObject>();
    objectsByName[retained.get()] = retained.get();
    check(createNamed(releaseStorage, retained.get(), 8), "create object for release lifecycle");
    check(stateFor(releaseStorage.bytes) != nullptr, "high layer creates metadata state");
    originalRelease = reinterpret_cast<Unary>(&fixtureRelease);
    reinterpret_cast<DWORD*>(releaseStorage.bytes)[A->refCountIndex] = 2;
    releaseHook(releaseStorage.bytes, nullptr);
    check(stateFor(releaseStorage.bytes) != nullptr && releaseSawMetadata,
          "nonfinal engine release preserves metadata");
    reinterpret_cast<DWORD*>(releaseStorage.bytes)[A->refCountIndex] = 1;
    releaseHook(releaseStorage.bytes, nullptr);
    check(stateFor(releaseStorage.bytes) == nullptr && !releaseSawMetadata,
          "final engine release clears metadata before native release callback");
    clearWithFixture(releaseStorage);
    check(retained->references == 1, "final engine clear releases retained native object");
    destroyEngine(releaseStorage);
}

static void testHookInstallConflict() {
    for (size_t i = 0; i < hookSlots.size(); ++i) {
        check(*reinterpret_cast<void**>(imageBase + hookSlots[i]) == imageBase + hookTargets[i],
              "relocated vtable slot matches expected original target");
    }
    void* original = *reinterpret_cast<void**>(imageBase + hookSlots[4]);
    *reinterpret_cast<void**>(imageBase + hookSlots[4]) = imageBase + 0x12345;
    check(!install(imageBase), "hook install refuses a mismatched original slot");
    for (size_t i = 0; i < hookSlots.size(); ++i) {
        if (i != 4) {
            check(*reinterpret_cast<void**>(imageBase + hookSlots[i]) == imageBase + hookTargets[i],
                  "conflict refusal leaves all other slots untouched");
        }
    }
    *reinterpret_cast<void**>(imageBase + hookSlots[4]) = original;
    check(install(imageBase), "hook install patches all supported slots");
    std::vector<void*> installed(hookSlots.size());
    for (size_t i = 0; i < hookSlots.size(); ++i) {
        installed[i] = *reinterpret_cast<void**>(imageBase + hookSlots[i]);
        check(installed[i] != imageBase + hookTargets[i], "supported vtable slot now points to hook");
    }
    check(base == imageBase && hitAddress == imageBase + A->hitTest &&
              originalCreate == reinterpret_cast<Message>(imageBase + A->create) &&
              originalRemove == reinterpret_cast<Message>(imageBase + A->remove),
          "install captures relocated native entry points");
    check(!install(imageBase), "duplicate install refuses already patched slots");
    for (size_t i = 0; i < hookSlots.size(); ++i) {
        check(*reinterpret_cast<void**>(imageBase + hookSlots[i]) == installed[i],
              "duplicate install does not alter the installed hooks");
    }
}

int wmain(int argc, wchar_t** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    AddVectoredExceptionHandler(1, [](EXCEPTION_POINTERS* exception) -> LONG {
        std::cerr << "EXCEPTION 0x" << std::hex << exception->ExceptionRecord->ExceptionCode
                  << " at " << exception->ExceptionRecord->ExceptionAddress;
        if (imageBase) std::cerr << " RVA 0x" <<
            (reinterpret_cast<BYTE*>(exception->ExceptionRecord->ExceptionAddress) - imageBase);
        std::cerr << "\n";
        return EXCEPTION_CONTINUE_SEARCH;
    });
    check(argc >= 2, "GFXEngine.dll path argument supplied");
    imageBase = mapImage(argv[1]);
    jump(imageBase + tNew, reinterpret_cast<void*>(&fixtureNew));
    jump(imageBase + tFree, reinterpret_cast<void*>(&fixtureFree));
    jump(imageBase + A->lookup, reinterpret_cast<void*>(&fixtureLookup));
    jump(imageBase + tPos, reinterpret_cast<void*>(&fixturePosition));
    jump(imageBase + tParent, reinterpret_cast<void*>(&fixtureParent));
    jump(imageBase + A->hitTest, reinterpret_cast<void*>(&fixtureHit));

    testHookInstallConflict();
    testCreateHitRangeAndOrdering();
    testLateHookLegacyBucketFour();
    testNativeHitParityZeroThroughFour();
    testNativeMoveParityAcrossBuckets();
    testMoveDuplicateClampAndRemove();
    testInvalidCreateLayersAndLifecycle();

    check(unknownFrees == 0, "all native CRT frees match fixture allocations");
    check(liveNativeAllocations.empty(), "all native list sentinels and nodes were released");
    check(nativeAllocations == nativeFrees, "fixture CRT allocation and free totals balance");
    std::cout << "PASS: " << checks << " checks; native create/move/remove, layers 0..99, hit order, "
              << "ownership, clamping, lifecycle and install refusal.\n";
    VirtualFree(imageBase, 0, MEM_RELEASE);
    return 0;
}

