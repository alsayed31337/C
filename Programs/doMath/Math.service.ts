// =============================
// =========== Lexer ===========
// =============================

export enum TokenType {
    // ** Value
    Number = 'Number', // Literal int/float
    
    // ** Level 4
    Plus = 'Plus', // +
    Minus = 'Minus', // -
    
    // ** Level 3
    Multiply = 'Multiply', // *
    Divide = 'Divide', // /
    
    // ** Level 2
    Power = 'Power', // ^

    // ** Level 1
    LeftParen = 'LeftParen', // (
    RightParen = 'RightParen', // )

    // ** Level N/A
    Function = 'Function', // (keywords) - sin()/cos()/...
    
    // ** Level Algo/Rules (Reordering the equation to solve things)
    // - quadratic equation to quadratic formula to solve the equation
    // ax^2+bx+c=0 to x=(-b+-sqrt(b^2-4ac))/(2a)

    // Shapes
    // Square
    // Rectangle Etc

    // ** Variables
    Variables = "Variables", // x - x=5; 5*x
    Equation = "Equation", // x - x=(2*1)/5
    FunctionNotation = "FunctionNotation", // CustomFunction f(x) / g(x)

    // Action
    Evaluate = "Evaluate",
    FindVariable = "FindVariable"

}

export interface Token {
    type: TokenType;
    value: string;
}

export class MathLexer {
    private input: string;
    private position: number = 0;
  
    constructor(input: string) {
      this.input = input.replace(/\s+/g, ''); // Remove whitespace
    }
  
    public getNextToken(): Token | null {
      if (this.position >= this.input.length) return null;
  
      const currentChar = this.input[this.position];
  
      // Check for numbers
      if (/\d/.test(currentChar)) {
        return this.extractNumber();
      }
  
      // Check for functions (e.g., cos, sin, log)
      if (/[a-zA-Z]/.test(currentChar)) {
        return this.extractFunction();
      }
  
      // Check for operators or parentheses
      switch (currentChar) {
        case '+':
          this.position++;
          return { type: TokenType.Plus, value: '+' };
        case '-':
          this.position++;
          return { type: TokenType.Minus, value: '-' };
        case '*':
          this.position++;
          return { type: TokenType.Multiply, value: '*' };
        case '/':
          this.position++;
          return { type: TokenType.Divide, value: '/' };
        case '^':
          this.position++;
          return { type: TokenType.Power, value: '^' };
        case '(':
          this.position++;
          return { type: TokenType.LeftParen, value: '(' };
        case ')':
          this.position++;
          return { type: TokenType.RightParen, value: ')' };
        default:
          throw new Error(`Unexpected character: ${currentChar}`);
      }
    }
  
    private extractNumber(): Token {
      let numberStr = '';
      while (/\d/.test(this.input[this.position])) {
        numberStr += this.input[this.position];
        this.position++;
      }
      return { type: TokenType.Number, value: numberStr };
    }
  
    private extractFunction(): Token {
      let funcStr = '';
      while (/[a-zA-Z]/.test(this.input[this.position])) {
        funcStr += this.input[this.position];
        this.position++;
      }
      return { type: TokenType.Function, value: funcStr };
    }
}
  

// =============================
// =========== Parse ===========
// =============================

export class MathParser {
    private lexer: MathLexer;
    private currentToken: Token | null;
  
    constructor(lexer: MathLexer) {
      this.lexer = lexer;
      this.currentToken = this.lexer.getNextToken();
    }
  
    private eat(tokenType: TokenType) {
      if (this.currentToken?.type === tokenType) {
        this.currentToken = this.lexer.getNextToken();
      } else {
        throw new Error(`Expected token ${tokenType} but found ${this.currentToken?.type}`);
      }
    }
  
    // Grammar rules
    // expr -> term ((PLUS | MINUS) term)*
    public parse(): number {
      return this.expr();
    }
  
    // expr -> term ((PLUS | MINUS) term)*
    private expr(): number {
      let result = this.term();
  
      while (this.currentToken && (this.currentToken.type === TokenType.Plus || this.currentToken.type === TokenType.Minus)) {
        if (this.currentToken.type === TokenType.Plus) {
          this.eat(TokenType.Plus);
          result += this.term();
        } else if (this.currentToken.type === TokenType.Minus) {
          this.eat(TokenType.Minus);
          result -= this.term();
        }
      }
  
      return result;
    }
  
    // term -> power ((MUL | DIV) power)*
    private term(): number {
      let result = this.power();
  
      while (this.currentToken && (this.currentToken.type === TokenType.Multiply || this.currentToken.type === TokenType.Divide)) {
        if (this.currentToken.type === TokenType.Multiply) {
          this.eat(TokenType.Multiply);
          result *= this.power();  // Multiplication uses power now
        } else if (this.currentToken.type === TokenType.Divide) {
          this.eat(TokenType.Divide);
          result /= this.power();  // Division uses power now
        }
      }
  
      return result;
    }
  
    // power -> factor (POW factor)*
    private power(): number {
      let result = this.factor();
  
      if (this.currentToken?.type === TokenType.Power) {
        this.eat(TokenType.Power);
        result = Math.pow(result, this.power());  // Right-associative
      }
  
      return result;
    }
  
    // factor -> NUMBER | LPAREN expr RPAREN | function
    private factor(): number {
      const token = this.currentToken;
  
      if (token?.type === TokenType.Number) {
        this.eat(TokenType.Number);
        let result = parseFloat(token.value);
        if (this.currentToken?.type === TokenType.LeftParen || this.currentToken?.type === TokenType.Number || this.currentToken?.type === TokenType.Function) {
            result *= this.factor();  // Implicit multiplication
        }
        return result
      } else if (token?.type === TokenType.LeftParen) {
        this.eat(TokenType.LeftParen);
        const result = this.expr();
        this.eat(TokenType.RightParen);
        return result;
      } else if (token?.type === TokenType.Function) {
        return this.functionCall();  // Parse a function call
      } else {
        throw new Error('Syntax error');
      }
    }
  
    // Handle function calls like cos(expr)
    private functionCall(): number {
      const functionName = this.currentToken!.value.toLowerCase(); // Capture function name
      this.eat(TokenType.Function);  // Move past the function name
      this.eat(TokenType.LeftParen);  // Expect '('
      const argument = this.expr();   // Evaluate the argument inside the parentheses
      this.eat(TokenType.RightParen);  // Expect ')'
  
      let result: number;
      switch (functionName) {
        case 'cos':
          result = Math.cos(argument);
          break;
        case 'sin':
          result = Math.sin(argument);
          break;
        case 'log':
          result = Math.log10(argument); // Natural logarithm
          break;
        case 'sqrt':
          result = Math.sqrt(argument); // Square root
          break;
        default:
          throw new Error(`Unknown function: ${functionName}`);
      }

      if (this.currentToken?.type === TokenType.LeftParen || this.currentToken?.type === TokenType.Number || this.currentToken?.type === TokenType.Function) {
        return result * this.factor();  // Implicit multiplication
      }
      return result;
    }
}