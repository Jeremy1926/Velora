#pragma once

#include <tuple>
#include <utility>
#include "Delegates/DelegateBase.h"
#include "Delegates/DelegateInstanceInterface.h"
#include "Templates/UnrealTemplate.h"
#include "UObject/WeakObjectPtr.h"

template<bool bConst, class UserClass, typename FuncType, int32 Layout, typename... VarTypes>
class TBaseUObjectMethodDelegateInstance;

template<bool bConst, class UserClass, int32 Layout, typename RetValType, typename... ParamTypes, typename... VarTypes>
class TBaseUObjectMethodDelegateInstance<bConst, UserClass, RetValType(ParamTypes...), Layout, VarTypes...> : public IBaseDelegateInstance<RetValType(ParamTypes...), Layout>
{
public:
    typedef std::conditional_t<bConst, RetValType (UserClass::*)(ParamTypes..., VarTypes...) const, RetValType (UserClass::*)(ParamTypes..., VarTypes...)> FMethodPtr;

    TBaseUObjectMethodDelegateInstance(std::conditional_t<bConst, const UserClass*, UserClass*> InUserObject, FMethodPtr InMethodPtr, VarTypes... Vars)
        : Handle(FDelegateHandle::GenerateNewHandle)
        , UserObject(const_cast<UserClass*>(InUserObject))
        , MethodPtr(InMethodPtr)
        , Payload(Vars...)
    {
    }

    UObject* GetUObject() const override
    {
        return (UObject*)UserObject.Get();
    }

    const void* GetObjectForTimerManager() const override
    {
        return UserObject.Get();
    }

    uint64 GetBoundProgramCounterForTimerManager() const override
    {
        return *(const uint64*)&MethodPtr;
    }

    bool HasSameObject(const void* InUserObject) const override
    {
        return UserObject.Get() == InUserObject;
    }

    bool IsSafeToExecute() const override
    {
        return !!UserObject.Get();
    }

    FDelegateHandle GetHandle() const override
    {
        return Handle;
    }

    void CreateCopy(std::conditional_t<Layout == 3, const FDelegateAllocation&, FDelegateBase&> Base) override
    {
        new (Base) TBaseUObjectMethodDelegateInstance(*this);
    }

    RetValType Execute(ParamTypes... Params) const override
    {
        return Invoke(UserObject.Get(), std::index_sequence_for<VarTypes...>(), Forward<ParamTypes>(Params)...);
    }

    bool ExecuteIfSafe(ParamTypes... Params) const override
    {
        if (auto ActualUserObject = UserObject.Get())
        {
            Invoke(ActualUserObject, std::index_sequence_for<VarTypes...>(), Forward<ParamTypes>(Params)...);

            return true;
        }

        return false;
    }

private:
    template<size_t... Indices>
    RetValType Invoke(UserClass* ActualUserObject, std::index_sequence<Indices...>, ParamTypes... Params) const
    {
        return (ActualUserObject->*MethodPtr)(Forward<ParamTypes>(Params)..., std::get<Indices>(Payload)...);
    }

    FDelegateHandle Handle;
    TWeakObjectPtr<UserClass> UserObject;
    FMethodPtr MethodPtr;
    std::tuple<VarTypes...> Payload;
};

template<typename FuncType, typename FunctorType, int32 Layout>
class TBaseFunctorDelegateInstance;

template<typename FunctorType, int32 Layout, typename RetValType, typename... ParamTypes>
class TBaseFunctorDelegateInstance<RetValType(ParamTypes...), FunctorType, Layout> : public IBaseDelegateInstance<RetValType(ParamTypes...), Layout>
{
public:
    explicit TBaseFunctorDelegateInstance(const FunctorType& InFunctor)
        : Handle(FDelegateHandle::GenerateNewHandle)
        , Functor(InFunctor)
    {
    }

    UObject* GetUObject() const override
    {
        return nullptr;
    }

    const void* GetObjectForTimerManager() const override
    {
        return nullptr;
    }

    uint64 GetBoundProgramCounterForTimerManager() const override
    {
        return 0;
    }

    bool HasSameObject(const void* InUserObject) const override
    {
        return false;
    }

    bool IsSafeToExecute() const override
    {
        return true;
    }

    FDelegateHandle GetHandle() const override
    {
        return Handle;
    }

    void CreateCopy(std::conditional_t<Layout == 3, const FDelegateAllocation&, FDelegateBase&> Base) override
    {
        new (Base) TBaseFunctorDelegateInstance(*this);
    }

    RetValType Execute(ParamTypes... Params) const override
    {
        return Functor(Forward<ParamTypes>(Params)...);
    }

    bool ExecuteIfSafe(ParamTypes... Params) const override
    {
        Functor(Forward<ParamTypes>(Params)...);

        return true;
    }

private:
    FDelegateHandle Handle;
    mutable FunctorType Functor;
};

template<typename FuncType, int32 Layout>
class TBaseStaticDelegateInstance;

template<int32 Layout, typename RetValType, typename... ParamTypes>
class TBaseStaticDelegateInstance<RetValType(ParamTypes...), Layout> : public IBaseDelegateInstance<RetValType(ParamTypes...), Layout>
{
public:
    typedef RetValType (*FFuncPtr)(ParamTypes...);

    explicit TBaseStaticDelegateInstance(FFuncPtr InStaticFuncPtr)
        : Handle(FDelegateHandle::GenerateNewHandle)
        , StaticFuncPtr(InStaticFuncPtr)
    {
    }

    UObject* GetUObject() const override
    {
        return nullptr;
    }

    const void* GetObjectForTimerManager() const override
    {
        return nullptr;
    }

    uint64 GetBoundProgramCounterForTimerManager() const override
    {
        return (uint64)StaticFuncPtr;
    }

    bool HasSameObject(const void* InUserObject) const override
    {
        return false;
    }

    bool IsSafeToExecute() const override
    {
        return true;
    }

    FDelegateHandle GetHandle() const override
    {
        return Handle;
    }

    void CreateCopy(std::conditional_t<Layout == 3, const FDelegateAllocation&, FDelegateBase&> Base) override
    {
        new (Base) TBaseStaticDelegateInstance(*this);
    }

    RetValType Execute(ParamTypes... Params) const override
    {
        return StaticFuncPtr(Forward<ParamTypes>(Params)...);
    }

    bool ExecuteIfSafe(ParamTypes... Params) const override
    {
        StaticFuncPtr(Forward<ParamTypes>(Params)...);

        return true;
    }

private:
    FDelegateHandle Handle;
    FFuncPtr StaticFuncPtr;
};
