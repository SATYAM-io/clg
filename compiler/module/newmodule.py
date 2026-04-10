input_str = ""
pos = 0

def error():
    raise Exception("Invalid expression!")

# F -> (E) | number
def F():
    global pos, input_str
    value = 0

    # Case: (E)
    if pos < len(input_str) and input_str[pos] == '(':
        pos += 1  # skip '('
        value = E()

        if pos < len(input_str) and input_str[pos] == ')':
            pos += 1  # skip ')'
        else:
            error()

    # Case: number (multi-digit)
    elif pos < len(input_str) and input_str[pos].isdigit():
        while pos < len(input_str) and input_str[pos].isdigit():
            value = value * 10 + int(input_str[pos])
            pos += 1
    else:
        error()

    return value


# T -> F (* F)*
def T():
    global pos, input_str
    value = F()

    while pos < len(input_str) and input_str[pos] == '*':
        pos += 1  # skip '*'
        value *= F()

    return value


# E -> T (+ T)*
def E():
    global pos, input_str
    value = T()

    while pos < len(input_str) and input_str[pos] == '+':
        pos += 1  # skip '+'
        value += T()

    return value


# Main driver
def main():
    global input_str, pos

    input_str = input("Enter expr (e.g., 2*3+4): ").replace(" ", "")
    pos = 0

    result = E()

    # Ensure full input is consumed
    if pos != len(input_str):
        error()

    print("Result:", result)


if __name__ == "__main__":
    main()