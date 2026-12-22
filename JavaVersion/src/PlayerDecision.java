public sealed interface PlayerDecision
        permits FoldAction, CheckAction, CallAction, RaiseAction, AllInAction, InvalidAction {
}
