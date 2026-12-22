#include "HUFFMAN_TREE.h"
#include "json.hpp"
#include <iostream>

static int failures = 0;

static void check(bool ok, const string& name) {
    if (!ok) ++failures;
    cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
}

static bool round_trips(const string& text) {
    HuffmanTree tree;
    tree.build_tree(text);
    return tree.decode_text(tree.encode_text(text)) == text;
}

int main() {
    check(round_trips("hello world"), "round trip: short text");
    check(round_trips("aaaa"), "round trip: one distinct character");
    check(round_trips(""), "round trip: empty text");
    check(round_trips("caf\xC3\xA9 \xF0\x9F\x93\xB1\n\ttabs"), "round trip: UTF-8 and whitespace");

    // Frequencies 5,9,12,13,16,45 have a known optimal cost of 224 bits.
    HuffmanTree tree;
    tree.build_tree(string(5, 'a') + string(9, 'b') + string(12, 'c') +
                    string(13, 'd') + string(16, 'e') + string(45, 'f'));
    string text = string(5, 'a') + string(9, 'b') + string(12, 'c') +
                  string(13, 'd') + string(16, 'e') + string(45, 'f');
    check(tree.encode_text(text).size() == 224, "codes are optimal for a known example");

    tree.build_tree("xyz");
    check(tree.encode_text("a").empty(), "rebuilding clears old codes");

    using nlohmann::json;
    json parsed = json::parse("{\"text\": \"a, \\\"b\\\"\\n}\", \"n\": 3}");
    string value = parsed["text"];
    check(value == "a, \"b\"\n}", "JSON strings keep commas, quotes and escapes");
    check(json::parse(parsed.dump()).dump() == parsed.dump(), "JSON output parses back");

    cout << (failures ? "FAILED\n" : "All tests passed\n");
    return failures ? 1 : 0;
}
