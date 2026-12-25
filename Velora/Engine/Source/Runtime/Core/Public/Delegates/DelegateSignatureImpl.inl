#pragma once

#include "Delegates/DelegateInstancesImpl.h"

struct FWeakObjectPtr;

template<typename FuncType>
class TDelegate;

template<typename RetValType, typename... ParamTypes>
class TDelegate<RetValType(ParamTypes...)> : public FDelegateBase
{
public:
    TDelegate()
    {
    }

    TDelegate(const TDelegate& Other)
    {
        *this = Other;
    }

    TDelegate& operator=(const TDelegate& Other)
    {
        if (&Other != this)
        {
            if (auto OtherInstance = Other.GetDelegateInstanceProtected())
                IDelegateInstance::WithLayout(OtherInstance, [&](auto, auto Layout) { ((IBaseDelegateInstance<RetValType(ParamTypes...), decltype(Layout)::value>*)OtherInstance)->CreateCopy(*this); });
            else
                Unbind();
        }

        return *this;
    }

    static TDelegate CreateStatic(RetValType (*InFunc)(ParamTypes...))
    {
        TDelegate Result;

        IDelegateInstance::WithLayout(nullptr, [&](auto, auto Layout) { new (Result) TBaseStaticDelegateInstance<RetValType(ParamTypes...), decltype(Layout)::value>(InFunc); });

        return Result;
    }

    template<class UserClass, typename... VarTypes>
    static TDelegate CreateUObject(UserClass* InUserObject, RetValType (UserClass::*InFunc)(ParamTypes..., VarTypes...), std::type_identity_t<VarTypes>... Vars)
    {
        TDelegate Result;

        IDelegateInstance::WithLayout(nullptr, [&](auto, auto Layout) { new (Result) TBaseUObjectMethodDelegateInstance<false, UserClass, RetValType(ParamTypes...), decltype(Layout)::value, VarTypes...>(InUserObject, InFunc, Vars...); });

        return Result;
    }

    template<class UserClass, typename... VarTypes>
    static TDelegate CreateUObject(const UserClass* InUserObject, RetValType (UserClass::*InFunc)(ParamTypes..., VarTypes...) const, std::type_identity_t<VarTypes>... Vars)
    {
        TDelegate Result;

        IDelegateInstance::WithLayout(nullptr, [&](auto, auto Layout) { new (Result) TBaseUObjectMethodDelegateInstance<true, UserClass, RetValType(ParamTypes...), decltype(Layout)::value, VarTypes...>(InUserObject, InFunc, Vars...); });

        return Result;
    }

    template<typename FunctorType>
    static TDelegate CreateLambda(FunctorType&& InFunctor)
    {
        TDelegate Result;

        IDelegateInstance::WithLayout(nullptr, [&](auto, auto Layout) { new (Result) TBaseFunctorDelegateInstance<RetValType(ParamTypes...), std::remove_reference_t<FunctorType>, decltype(Layout)::value>(InFunctor); });

        return Result;
    }

    template<typename FunctorType>
    void BindLambda(FunctorType&& InFunctor)
    {
        *this = CreateLambda(Forward<FunctorType>(InFunctor));
    }

    bool IsBound() const
    {
        auto Instance = GetDelegateInstanceProtected();

        return Instance && IDelegateInstance::IsSafeToExecute(Instance);
    }

    bool ExecuteIfBound(ParamTypes... Params) const
    {
        auto Instance = GetDelegateInstanceProtected();

        return Instance && IDelegateInstance::WithLayout(Instance, [&](auto, auto Layout) { return ((IBaseDelegateInstance<RetValType(ParamTypes...), decltype(Layout)::value>*)Instance)->ExecuteIfSafe(Forward<ParamTypes>(Params)...); });
    }
};

template<typename RetValType, typename... ParamTypes>
class TBaseMulticastDelegate;

template<typename... ParamTypes>
class TBaseMulticastDelegate<void, ParamTypes...> : public FMulticastDelegateBase<FWeakObjectPtr>
{
public:
    typedef TDelegate<void(ParamTypes...)> FDelegate;

    FDelegateHandle AddStatic(void (*InFunc)(ParamTypes...))
    {
        return AddDelegateInstance(FDelegate::CreateStatic(InFunc));
    }

    template<class UserClass, typename... VarTypes>
    FDelegateHandle AddUObject(UserClass* InUserObject, void (UserClass::*InFunc)(ParamTypes..., VarTypes...), std::type_identity_t<VarTypes>... Vars)
    {
        return AddDelegateInstance(FDelegate::CreateUObject(InUserObject, InFunc, Vars...));
    }

    template<typename FunctorType>
    FDelegateHandle AddLambda(FunctorType&& InFunctor)
    {
        return AddDelegateInstance(FDelegate::CreateLambda(Forward<FunctorType>(InFunctor)));
    }

    bool Remove(FDelegateHandle InHandle)
    {
        return InHandle.IsValid() && this->RemoveDelegateInstance(InHandle);
    }

    void Broadcast(ParamTypes... Params) const
    {
        bool NeedsCompaction = false;

        this->LockInvocationList();

        const auto& LocalInvocationList = this->GetInvocationList();

        for (int32 InvocationListIndex = LocalInvocationList.Num() - 1; InvocationListIndex >= 0; --InvocationListIndex)
        {
            auto DelegateInstance = this->GetDelegateInstanceProtectedHelper(LocalInvocationList[InvocationListIndex]);

            if (!DelegateInstance || !IDelegateInstance::WithLayout(DelegateInstance, [&](auto, auto Layout) { return ((IBaseDelegateInstance<void(ParamTypes...), decltype(Layout)::value>*)DelegateInstance)->ExecuteIfSafe(Params...); }))
                NeedsCompaction = true;
        }

        this->UnlockInvocationList();

        if (NeedsCompaction)
            const_cast<TBaseMulticastDelegate*>(this)->CompactInvocationList();
    }
};

template<typename RetValType, typename... ParamTypes>
class TMulticastDelegate;

template<typename... ParamTypes>
class TMulticastDelegate<void, ParamTypes...> : public TBaseMulticastDelegate<void, ParamTypes...>
{
};
