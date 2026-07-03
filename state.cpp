#include <iostream>

class Context;

class State {
protected:
    Context* context_;

public:
    virtual ~State() = default;

    void SetContext(Context* context) {
        context_ = context;
    }

    virtual void Handle1() = 0;
    virtual void Handle2() = 0;
};

class Context {
private:
    State* state_;

public:
    explicit Context(State* state) : state_(nullptr) {
        TransitionTo(state);
    }

    ~Context() {
        delete state_;
    }

    void TransitionTo(State* state) {
        std::cout << "Context: Transitioning to new state\n";
        if (state_) delete state_;
        state_ = state;
        state_->SetContext(this);
    }

    void Request1() {
        state_->Handle1();
    }

    void Request2() {
        state_->Handle2();
    }
};

class ConcreteStateA : public State {
public:
    void Handle1() override {
        std::cout << "StateA: Handling request1. Switching to StateB\n";
        context_->TransitionTo(new ConcreteStateB);
    }

    void Handle2() override {
        std::cout << "StateA: Handling request2\n";
    }
};

class ConcreteStateB : public State {
public:
    void Handle1() override {
        std::cout << "StateB: Handling request1\n";
    }

    void Handle2() override {
        std::cout << "StateB: Handling request2. Switching to StateA\n";
        context_->TransitionTo(new ConcreteStateA);
    }
};

int main() {
    Context context(new ConcreteStateA);

    context.Request1();  
    context.Request2(); 
    context.Request1();  

    return 0;
}