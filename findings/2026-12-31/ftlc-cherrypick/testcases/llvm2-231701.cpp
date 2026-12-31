#ifndef CMN_LINTER_NO_REDUNDANT_INIT_CONDITION_HPP
#define CMN_LINTER_NO_REDUNDANT_INIT_CONDITION_HPP

#include "../linter.hpp"

namespace my {

struct NoRedundantInitConditionVisitor final : RecursiveASTVisitor<NoRedundantInitConditionVisitor> {
    using Self_ = NoRedundantInitConditionVisitor;
    using Base_ = RecursiveASTVisitor<NoRedundantInitConditionVisitor>;

    [[nodiscard]] static constexpr bool VisitIfStmt(IfStmt const* const is) {
        if (is->isConstexpr()) {
            return ce_continue_processing;
        }
        if (Self_::is_redundant_(is->getInit(), is->getCond())) {
            REPORT(ce_no_redundant_init_condition, is);
            return ce_continue_processing;
        }
        if (is->getInit() || is->getConditionVariable()) {
            return ce_continue_processing;
        }
        Self_::check_single_use_condition_(is->getCond(), is);
        return ce_continue_processing;
    }

    [[nodiscard]] static constexpr bool VisitSwitchStmt(SwitchStmt const* const ss) {
        if (Self_::is_redundant_(ss->getInit(), ss->getCond())) {
            REPORT(ce_no_redundant_init_condition, ss);
            return ce_continue_processing;
        }
        if (ss->getInit() || ss->getConditionVariable()) {
            return ce_continue_processing;
        }
        Self_::check_single_use_condition_(ss->getCond(), ss);
        return ce_continue_processing;
    }

    [[nodiscard]] static constexpr bool VisitForStmt(ForStmt const* const fs) {
        if (fs->getInit() || fs->getConditionVariable()) {
            return ce_continue_processing;
        }
        Self_::check_single_use_condition_(fs->getCond(), fs);
        return ce_continue_processing;
    }

    [[nodiscard]] static constexpr bool VisitCXXForRangeStmt(CXXForRangeStmt const* const range_stmt) {
        if (range_stmt->getInit()) {
            return ce_continue_processing;
        }
        Self_::check_single_use_condition_(range_stmt->getRangeInit(), range_stmt);
        return ce_continue_processing;
    }

private:
    struct UseCountVisitor_ final : RecursiveASTVisitor<UseCountVisitor_> {
        using Base_        = RecursiveASTVisitor<UseCountVisitor_>;
        VarDecl const* vd  = {};
        std::size_t    cnt = {};

        FORCE_INLINE explicit constexpr UseCountVisitor_(VarDecl const* const x) noexcept : vd{x} {
        }

        [[nodiscard]] constexpr bool TraverseVarDecl(VarDecl* const x) {
            if (x == vd) {
                return ce_continue_processing;
            }
            return this->Base_::TraverseVarDecl(x);
        }

        [[nodiscard]] constexpr bool VisitDeclRefExpr(DeclRefExpr const* const dre) {
            if (dre && dre->getDecl()->getCanonicalDecl() == vd->getCanonicalDecl()) {
                ++cnt;
            }
            return ce_continue_processing;
        }
    };

    struct ConditionVariableVisitor_ final : RecursiveASTVisitor<ConditionVariableVisitor_> {
        using Base_ = RecursiveASTVisitor<ConditionVariableVisitor_>;
        SourceLocation target_loc;
        SourceLocation vd_loc;
        VarDecl const* vd = {};

        FORCE_INLINE explicit constexpr ConditionVariableVisitor_(SourceLocation const loc) noexcept : target_loc{loc} {
        }

        [[nodiscard]] FORCE_INLINE static constexpr bool shouldVisitLambdaBody() noexcept {
            return false;
        }

        [[nodiscard]] constexpr bool VisitDeclRefExpr(DeclRefExpr const* const dre) {
            if (!dre) {
                return ce_continue_processing;
            }
            auto const candidate = clang::dyn_cast<VarDecl>(dre->getDecl());
            if (!candidate || !Self_::is_local_variable_(candidate) || !candidate->getInit()) {
                return ce_continue_processing;
            }
            auto const candidate_loc = g_sm->getExpansionLoc(candidate->getLocation());
            if (candidate_loc.isInvalid() || target_loc.isInvalid() ||
                g_sm->getFileID(candidate_loc) != g_sm->getFileID(target_loc) ||
                !g_sm->isBeforeInTranslationUnit(candidate_loc, target_loc)) {
                return ce_continue_processing;
            }
            if (!vd || g_sm->isBeforeInTranslationUnit(vd_loc, candidate_loc)) {
                vd     = candidate;
                vd_loc = candidate_loc;
            }
            return ce_continue_processing;
        }
    };

    class DependencyReferenceVisitor_ final : public RecursiveASTVisitor<DependencyReferenceVisitor_> {
        using Self_                                                        = DependencyReferenceVisitor_;
        cmn::NonNull<cmn::Appender<NamedDecl const*> const*> dependencies_ = {};
        bool                                                 matched_      = {};

    public:
        FORCE_INLINE explicit constexpr DependencyReferenceVisitor_(
            cmn::Appender<NamedDecl const*> const* const dependencies) noexcept : dependencies_{dependencies} {
        }

        [[nodiscard]] FORCE_INLINE constexpr bool is_matched() const noexcept {
            return matched_;
        }

        [[nodiscard]] constexpr bool VisitDeclRefExpr(DeclRefExpr const* const dre) {
            if (dre && this->matches_(dre->getDecl())) {
                matched_ = true;
            }
            return ce_continue_processing;
        }

        [[nodiscard]] constexpr bool VisitMemberExpr(MemberExpr const* const me) {
            if (me && this->matches_(me->getMemberDecl())) {
                matched_ = true;
            }
            return ce_continue_processing;
        }

    private:
        [[nodiscard]] FORCE_INLINE constexpr bool matches_(NamedDecl const* const decl) const noexcept {
            return decl && cmn::any_of(
                               [decl](auto const dependency) noexcept {
                                   return dependency->getCanonicalDecl() == decl->getCanonicalDecl();
                               },
                               cmn::as_range(*dependencies_));
        }
    };

    class IntervalModificationVisitor_ final : public RecursiveASTVisitor<IntervalModificationVisitor_> {
        using Self_                                                             = NoRedundantInitConditionVisitor;
        cmn::NonNull<cmn::Appender<NamedDecl const*> const*> dependencies_      = {};
        SourceLocation                                       begin_             = {};
        SourceLocation                                       end_               = {};
        bool                                                 possibly_modified_ = {};

    public:
        FORCE_INLINE explicit constexpr IntervalModificationVisitor_(
            cmn::Appender<NamedDecl const*> const* const dependencies, SourceLocation const begin,
            SourceLocation const end) noexcept : dependencies_{dependencies}, begin_{begin}, end_{end} {
        }

        [[nodiscard]] FORCE_INLINE constexpr auto const& get_possibly_modified() const noexcept {
            return possibly_modified_;
        }

        [[nodiscard]] FORCE_INLINE static constexpr bool shouldVisitLambdaBody() noexcept {
            return false;
        }

        [[nodiscard]] constexpr bool VisitExpr(Expr const* const expr) {
            if (expr && Self_::is_between_(expr->getBeginLoc(), begin_, end_) && expr->HasSideEffects(*g_ctx, true)) {
                possibly_modified_ = true;
            }
            return ce_continue_processing;
        }

        [[nodiscard]] constexpr bool VisitStmt(Stmt const* const stmt) {
            if (!stmt || !Self_::is_between_(stmt->getBeginLoc(), begin_, end_)) {
                return ce_continue_processing;
            }
            if (clang::isa<DeclStmt, IfStmt, SwitchStmt, ForStmt, CXXForRangeStmt, WhileStmt, DoStmt, ReturnStmt,
                    CoreturnStmt, BreakStmt, ContinueStmt, GotoStmt, IndirectGotoStmt, LabelStmt, CaseStmt, DefaultStmt,
                    CXXTryStmt>(stmt)) {
                possibly_modified_ = true;
            }
            return ce_continue_processing;
        }

        [[nodiscard]] constexpr bool VisitBinaryOperator(BinaryOperator const* const op) {
            if (!op || !Self_::is_between_(op->getOperatorLoc(), begin_, end_) || !op->isAssignmentOp()) {
                return ce_continue_processing;
            }
            if (this->references_dependency_(op->getLHS())) {
                possibly_modified_ = true;
            }
            return ce_continue_processing;
        }

        [[nodiscard]] constexpr bool VisitUnaryOperator(UnaryOperator const* const op) {
            if (!op || !Self_::is_between_(op->getOperatorLoc(), begin_, end_) || !op->isIncrementDecrementOp()) {
                return ce_continue_processing;
            }
            if (this->references_dependency_(op->getSubExpr())) {
                possibly_modified_ = true;
            }
            return ce_continue_processing;
        }

        [[nodiscard]] constexpr bool VisitCallExpr(CallExpr const* const call) {
            if (call && Self_::is_between_(call->getBeginLoc(), begin_, end_) && call->HasSideEffects(*g_ctx)) {
                possibly_modified_ = true;
            }
            return ce_continue_processing;
        }

    private:
        [[nodiscard]] constexpr bool references_dependency_(Expr const* const expr) const {
            if (!expr) {
                return false;
            }
            auto visitor = DependencyReferenceVisitor_{dependencies_};
            visitor.TraverseStmt(const_cast<Expr*>(expr));
            return visitor.is_matched();
        }
    };

    class InitReferenceVisitor_ final : public RecursiveASTVisitor<InitReferenceVisitor_> {
        cmn::Appender<NamedDecl const*> dependencies_;

    public:
        [[nodiscard]] FORCE_INLINE constexpr auto const& get_dependencies() const noexcept {
            return dependencies_;
        }

        [[nodiscard]] FORCE_INLINE static constexpr bool shouldVisitLambdaBody() noexcept {
            return false;
        }

        [[nodiscard]] constexpr bool VisitDeclRefExpr(DeclRefExpr const* const dre) {
            if (!dre) {
                return ce_continue_processing;
            }
            auto const vd = clang::dyn_cast<VarDecl>(dre->getDecl());
            if (!vd || vd->isConstexpr()) {
                return ce_continue_processing;
            }
            if (vd->isLocalVarDeclOrParm() || vd->hasGlobalStorage()) {
                this->add_dependency_(vd);
            }
            return ce_continue_processing;
        }

        [[nodiscard]] constexpr bool VisitMemberExpr(MemberExpr const* const me) {
            if (!me) {
                return ce_continue_processing;
            }
            auto const member = me->getMemberDecl();
            if (auto const field = clang::dyn_cast<FieldDecl>(member)) {
                this->add_dependency_(field);
                return ce_continue_processing;
            }
            if (auto const vd = clang::dyn_cast<VarDecl>(member);
                vd && !vd->isConstexpr() && (vd->isLocalVarDeclOrParm() || vd->hasGlobalStorage())) {
                this->add_dependency_(vd);
            }
            return ce_continue_processing;
        }

    private:
        constexpr void add_dependency_(NamedDecl const* const decl) {
            if (!decl) {
                return;
            }
            for (auto const dependency : dependencies_) {
                if (dependency->getCanonicalDecl() == decl->getCanonicalDecl()) {
                    return;
                }
            }
            dependencies_.emplace_back(decl);
        }
    };

    [[nodiscard]] static constexpr bool is_between_(SourceLocation const loc, SourceLocation const first,
        SourceLocation const last) {
        auto const expanded_loc   = g_sm->getExpansionLoc(loc);
        auto const expanded_first = g_sm->getExpansionLoc(first);
        auto const expanded_last  = g_sm->getExpansionLoc(last);
        return expanded_loc.isValid() && expanded_first.isValid() && expanded_last.isValid() &&
               g_sm->isBeforeInTranslationUnit(expanded_first, expanded_loc) &&
               g_sm->isBeforeInTranslationUnit(expanded_loc, expanded_last);
    }

    [[nodiscard]] static constexpr bool is_descendant_of_(Stmt const* const stmt, Stmt const* const ancestor) {
        if (!stmt || !ancestor) {
            return false;
        }
        if (stmt == ancestor) {
            return true;
        }
        auto node = DynTypedNode::create(*stmt);
        while (true) {
            auto const parents = g_ctx->getParents(node);
            if (parents.empty()) {
                return false;
            }
            auto const& parent = parents[0];
            if (auto const parent_stmt = parent.get<Stmt>()) {
                if (parent_stmt == ancestor) {
                    return true;
                }
                node = DynTypedNode::create(*parent_stmt);
            } else if (auto const parent_decl = parent.get<Decl>()) {
                node = DynTypedNode::create(*parent_decl);
            } else {
                return false;
            }
        }
    }

    [[nodiscard]] static constexpr bool is_declared_within_(VarDecl const* const vd, Stmt const* const scope) {
        if (!vd || !scope) {
            return false;
        }
        auto node = DynTypedNode::create(*vd);
        while (true) {
            auto const parents = g_ctx->getParents(node);
            if (parents.empty()) {
                return false;
            }
            auto const& parent = parents[0];
            if (auto const parent_stmt = parent.get<Stmt>()) {
                if (parent_stmt == scope) {
                    return true;
                }
                node = DynTypedNode::create(*parent_stmt);
            } else if (auto const parent_decl = parent.get<Decl>()) {
                node = DynTypedNode::create(*parent_decl);
            } else {
                return false;
            }
        }
    }

    [[nodiscard]] static constexpr bool is_inside_loop_with_external_variable_(Stmt const* const stmt,
        VarDecl const* const                                                                     vd) {
        if (!stmt || !vd) {
            return false;
        }
        auto node = DynTypedNode::create(*stmt);
        while (true) {
            auto const parents = g_ctx->getParents(node);
            if (parents.empty()) {
                return false;
            }
            auto const& parent = parents[0];
            if (auto const fs = parent.get<ForStmt>();
                fs && Self_::is_descendant_of_(stmt, fs->getBody()) && !Self_::is_declared_within_(vd, fs->getBody())) {
                return true;
            }
            if (auto const fs = parent.get<CXXForRangeStmt>();
                fs && Self_::is_descendant_of_(stmt, fs->getBody()) && !Self_::is_declared_within_(vd, fs->getBody())) {
                return true;
            }
            if (auto const ws = parent.get<WhileStmt>();
                ws && Self_::is_descendant_of_(stmt, ws->getBody()) && !Self_::is_declared_within_(vd, ws->getBody())) {
                return true;
            }
            if (auto const ds = parent.get<DoStmt>();
                ds && Self_::is_descendant_of_(stmt, ds->getBody()) && !Self_::is_declared_within_(vd, ds->getBody())) {
                return true;
            }
            if (auto const parent_stmt = parent.get<Stmt>()) {
                node = DynTypedNode::create(*parent_stmt);
            } else if (auto const parent_decl = parent.get<Decl>()) {
                node = DynTypedNode::create(*parent_decl);
            } else {
                return false;
            }
        }
    }

    [[nodiscard]] static constexpr DeclStmt const* get_decl_stmt_(VarDecl const* const vd) {
        if (!vd) {
            return {};
        }
        for (auto const parents = g_ctx->getParents(*vd); auto const& parent : parents) {
            if (auto const ds = parent.get<DeclStmt>()) {
                return ds;
            }
        }
        return {};
    }

    static constexpr void check_single_use_condition_(Expr const* const cond, Stmt const* const stmt) {
        if (!cond) {
            return;
        }
        auto const vd = Self_::get_condition_variable_(cond, stmt);
        if (!vd || vd->isImplicit() || clang::isa<ParmVarDecl>(vd) || !Self_::is_local_variable_(vd) ||
            Self_::is_inside_loop_with_external_variable_(stmt, vd)) {
            return;
        }
        auto const function = Self_::get_function_(vd->getDeclContext());
        if (!function || !function->getBody() || !Self_::is_descendant_of_(stmt, function->getBody()) ||
            Self_::count_uses_(function->getBody(), vd) != Self_::count_uses_(stmt, vd)) {
            return;
        }
        auto const decl_stmt = Self_::get_decl_stmt_(vd);
        auto const init      = vd->getInit();
        if (!decl_stmt || !init || !decl_stmt->isSingleDecl()) {
            return;
        }
        auto init_visitor = InitReferenceVisitor_{};
        init_visitor.TraverseStmt(const_cast<Expr*>(init));
        auto const begin = g_sm->getExpansionLoc(decl_stmt->getEndLoc());
        auto const end   = g_sm->getExpansionLoc(stmt->getBeginLoc());
        if (!begin.isValid() || !end.isValid() || !g_sm->isBeforeInTranslationUnit(begin, end)) {
            return;
        }
        auto interval_visitor = IntervalModificationVisitor_{&init_visitor.get_dependencies(), begin, end};
        interval_visitor.TraverseStmt(function->getBody());
        if (interval_visitor.get_possibly_modified()) {
            return;
        }
        REPORT(ce_no_redundant_init_condition, stmt);
    }

    [[nodiscard]] static constexpr VarDecl const* get_condition_variable_(Expr const* const cond,
        Stmt const* const                                                                   stmt) {
        if (!cond || !stmt) {
            return {};
        }
        auto const target_loc = g_sm->getExpansionLoc(stmt->getBeginLoc());
        if (target_loc.isInvalid()) {
            return {};
        }
        auto visitor = ConditionVariableVisitor_{target_loc};
        visitor.TraverseStmt(const_cast<Expr*>(cond));
        return visitor.vd;
    }

    [[nodiscard]] static constexpr bool is_redundant_(Stmt const* const init, Expr const* const cond) {
        if (!init || !cond) {
            return false;
        }
        auto const ds = clang::dyn_cast<DeclStmt>(init);
        if (!ds) {
            return false;
        }
        auto const vd = clang::dyn_cast<VarDecl>(ds->getSingleDecl());
        if (!vd) {
            return false;
        }
        auto const dre = clang::dyn_cast<DeclRefExpr>(cond->IgnoreParenImpCasts());
        return dre && dre->getDecl() == vd;
    }

    [[nodiscard]] static constexpr bool is_range_for_variable_(VarDecl const* const vd) {
        if (!vd) {
            return false;
        }
        for (auto const decl_parents = g_ctx->getParents(*vd); auto const& parent : decl_parents) {
            auto const ds = parent.get<DeclStmt>();
            if (!ds) {
                continue;
            }
            for (auto const stmt_parents = g_ctx->getParents(*ds); auto const& stmt_parent : stmt_parents) {
                if (auto const fs = stmt_parent.get<CXXForRangeStmt>();
                    fs && fs->getLoopVariable() &&
                    fs->getLoopVariable()->getCanonicalDecl() == vd->getCanonicalDecl()) {
                    return true;
                }
            }
        }
        return false;
    }

    [[nodiscard]] FORCE_INLINE static constexpr bool is_local_variable_(VarDecl const* const vd) {
        return vd && !vd->isImplicit() && vd->isLocalVarDecl() && vd->hasLocalStorage() &&
               !Self_::is_range_for_variable_(vd);
    }

    [[nodiscard]] static constexpr FunctionDecl const* get_function_(DeclContext const* dc) {
        while (dc) {
            if (auto const fd = llvm::dyn_cast<FunctionDecl>(dc)) {
                return fd;
            }
            dc = dc->getParent();
        }
        return nullptr;
    }

    [[nodiscard]] static constexpr Stmt const* get_function_body_(VarDecl const* const vd) {
        auto const function = Self_::get_function_(vd->getDeclContext());
        return function ? function->getBody() : nullptr;
    }

    [[nodiscard]] static constexpr std::size_t count_uses_(Stmt const* const stmt, VarDecl const* const vd) {
        if (!stmt) {
            return 0;
        }
        auto visitor = UseCountVisitor_{vd};
        visitor.TraverseStmt(const_cast<Stmt*>(stmt));
        return visitor.cnt;
    }
};

} // namespace my

#endif
