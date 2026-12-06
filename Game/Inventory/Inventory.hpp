#pragma once

#include <algorithm>
#include <string>
#include <vector>

namespace Valenne {

struct InventoryItem {
    std::string id;
    int quantity = 0;
    int maxStack = 99;
};

class Inventory {
public:
    bool add(const std::string& id, int quantity, int maxStack = 99) {
        if (id.empty() || quantity <= 0 || maxStack <= 0 || quantity > maxStack) return false;
        auto item = find(id);
        if (item != items_.end()) {
            if (item->maxStack != maxStack || item->quantity > maxStack - quantity) return false;
            item->quantity += quantity;
        } else {
            items_.push_back({id, quantity, maxStack});
        }
        return true;
    }

    bool remove(const std::string& id, int quantity) {
        if (quantity <= 0) return false;
        auto item = find(id);
        if (item == items_.end() || item->quantity < quantity) return false;
        item->quantity -= quantity;
        if (item->quantity == 0) items_.erase(item);
        return true;
    }

    // Consuming an item removes it from the inventory and returns whether that succeeded.
    bool use(const std::string& id) { return remove(id, 1); }

    int count(const std::string& id) const {
        const auto item = find(id);
        return item == items_.end() ? 0 : item->quantity;
    }

    const std::vector<InventoryItem>& items() const { return items_; }

private:
    auto find(const std::string& id) {
        return std::find_if(items_.begin(), items_.end(), [&](const InventoryItem& item) { return item.id == id; });
    }

    auto find(const std::string& id) const {
        return std::find_if(items_.begin(), items_.end(), [&](const InventoryItem& item) { return item.id == id; });
    }

    std::vector<InventoryItem> items_;
};

} // namespace Valenne
