# LL(1) Parser for the grammar:
# S -> A B
# A -> a A | ε
# B -> b B | ε

# Parsing Table (None = error)
# Rows: non-terminals, Cols: terminals (a, b, $)
PARSE_TABLE = {
    'S': {'a': ['A', 'B'], 'b': ['A', 'B'], '$': ['A', 'B']},
    'A': {'a': ['a', 'A'], 'b': ['ε'],      '$': ['ε']},
    'B': {'a': None,        'b': ['b', 'B'], '$': ['ε']},
}

TERMINALS     = {'a', 'b', '$'}
NON_TERMINALS = {'S', 'A', 'B'}
START_SYMBOL  = 'S'


def parse(input_string):
    # Append end marker
    tokens = list(input_string.strip()) + ['$']
    stack  = ['$', START_SYMBOL]          # bottom of stack is $, top is S
    idx    = 0                            # current position in tokens

    print(f"\n{'='*60}")
    print(f"  Input: {input_string if input_string else 'ε (empty)'}")
    print(f"{'='*60}")
    print(f"{'Stack':<25} {'Input Buffer':<20} {'Action'}")
    print(f"{'-'*60}")

    def stack_str():
        return ''.join(reversed(stack))  # top of stack on the right for readability

    while True:
        top    = stack[-1]
        curr   = tokens[idx]
        buf    = ''.join(tokens[idx:])

        # ── ACCEPT ──────────────────────────────────────────────
        if top == '$' and curr == '$':
            print(f"{stack_str():<25} {buf:<20} ACCEPT ✓")
            return True

        # ── ERROR: both are $ but not matched (shouldn't happen) ─
        if top == '$':
            print(f"{stack_str():<25} {buf:<20} ERROR — stack empty but input remains")
            return False

        # ── MATCH terminal ──────────────────────────────────────
        if top in TERMINALS:
            if top == curr:
                print(f"{stack_str():<25} {buf:<20} Match '{curr}'")
                stack.pop()
                idx += 1
            else:
                print(f"{stack_str():<25} {buf:<20} ERROR — expected '{top}', got '{curr}'")
                return False

        # ── EXPAND non-terminal ─────────────────────────────────
        elif top in NON_TERMINALS:
            production = PARSE_TABLE.get(top, {}).get(curr)

            if production is None:
                print(f"{stack_str():<25} {buf:<20} ERROR — no rule for M[{top}, {curr}]")
                return False

            # Format action string
            if production == ['ε']:
                action = f"{top} → ε"
            else:
                action = f"{top} → {''.join(production)}"

            print(f"{stack_str():<25} {buf:<20} {action}")

            stack.pop()
            # Push production in reverse so leftmost symbol ends up on top
            if production != ['ε']:
                for symbol in reversed(production):
                    stack.append(symbol)

        else:
            print(f"{stack_str():<25} {buf:<20} ERROR — unknown symbol '{top}'")
            return False


def main():
    test_inputs = ['aaabbb', 'abbb', 'aaa', 'bba', 'ab', '']

    for s in test_inputs:
        result = parse(s)
        print(f"  Result: {'ACCEPTED' if result else 'REJECTED'}\n")


if __name__ == '__main__':
    main()