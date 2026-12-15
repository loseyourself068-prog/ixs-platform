#pragma once
#include "ixs/result.hpp"
#include <cstddef>
#include <cstdint>
#include <deque>
#include <string>
#include <span>
#include <optional>
#include <vector>
#include <map>
#include <string_view>

namespace ixs::widget {
struct Rect { std::int32_t x{},y{},width{},height{}; };
struct Color { std::uint8_t r{},g{},b{},a{255}; };
struct Event { std::uint32_t type{},target{}; std::int32_t x{},y{}; std::uint64_t value{}; };
class EventQueue {
public:
    explicit EventQueue(std::size_t capacity=256);
    Result<void> push(Event event);
    bool pop(Event& event);
    std::size_t size() const noexcept;
private:
    std::size_t capacity_;
    std::deque<Event> queue_;
};
class Canvas {
public:
    Canvas(std::uint32_t width,std::uint32_t height,std::size_t max_pixels=16U*1024U*1024U);
    Result<void> clear(Color color);
    Result<void> fill(Rect rect,Color color);
    Result<void> outline(Rect rect,Color color);
    Result<void> line(std::int32_t x0,std::int32_t y0,std::int32_t x1,std::int32_t y1,Color color);
    std::span<const std::byte> pixels() const noexcept;
    std::uint32_t width() const noexcept;
    std::uint32_t height() const noexcept;
private:
    void pixel(std::int32_t x,std::int32_t y,Color color) noexcept;
    std::uint32_t width_{},height_{};
    std::vector<std::byte> pixels_;
};
struct Node { std::uint32_t id{}; Rect bounds{}; std::string role; std::string label; bool focusable{false}; };
Result<void> validate_tree(const std::vector<Node>& nodes,std::size_t max_nodes=1024);
std::optional<std::uint32_t> hit_test(const std::vector<Node>& nodes,
                                      std::int32_t x, std::int32_t y);
std::vector<std::uint32_t> focus_order(const std::vector<Node>& nodes);
std::optional<std::uint32_t> next_focus(const std::vector<Node>& nodes,
                                        std::uint32_t current, int direction);

enum class Axis { Horizontal, Vertical };
struct LayoutItem { std::uint32_t id{}; std::uint32_t weight{1}; };
Result<std::vector<Rect>> distribute(Rect bounds, std::span<const LayoutItem> items,
                                     Axis axis, std::int32_t gap = 0);

class Storage {
public:
    explicit Storage(std::size_t quota_bytes);
    Result<void> set(std::string key, std::vector<std::byte> value);
    std::optional<std::span<const std::byte>> get(const std::string& key) const;
    bool erase(const std::string& key);
    void clear() noexcept;
    std::size_t used() const noexcept;
    std::size_t quota() const noexcept;
    std::size_t size() const noexcept;
private:
    std::size_t quota_{};
    std::size_t used_{};
    std::map<std::string,std::vector<std::byte>> values_;
};

class ResourceBundle {
public:
    Result<void> add(std::string name, std::vector<std::byte> bytes);
    bool erase(const std::string& name);
    std::optional<std::span<const std::byte>> find(const std::string& name) const;
    std::size_t size() const noexcept;
    Result<std::vector<std::byte>> serialize(std::size_t maximum_size = 16U*1024U*1024U) const;
    static Result<ResourceBundle> parse(std::span<const std::byte> bytes,
                                        std::size_t maximum_size = 16U*1024U*1024U);
private:
    std::map<std::string,std::vector<std::byte>> resources_;
};
}
