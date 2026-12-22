#pragma once

namespace poker {

    enum class ActionType {
        Fold,
        Check,
        Call,
        Raise,
        AllIn,
        Invalid
    };

    struct Action {
        ActionType type{ ActionType::Fold };
        int amount{ 0 }; // для Raise — итоговая ставка раунда
    };

} // namespace poker
