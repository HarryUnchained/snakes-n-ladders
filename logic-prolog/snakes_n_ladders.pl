% --- The Board ---
% These replace the Map/Array from C++/C.
% snake(Head, Tail).
snake(99, 55).
snake(50, 30).
snake(67, 47).
snake(28, 9).

% ladder(Bottom, Top).
ladder(2, 14).
ladder(30, 70).
ladder(35, 45).

% mine(Location).
mine(24).
mine(85).
mine(48).
mine(77).

% --- RULES: Logic for moving and checking squares ---

% 1. Calculate new position
% resolve_move(CurrentPos, FinalPos, StatusMessage).

% Case A: Snake
resolve_move(Pos, Tail, Msg) :-
    snake(Pos, Tail),
    format(string(Msg), '🐍 SNAKE! Fell from ~d to ~d', [Pos, Tail]).

% Case B: Ladder
resolve_move(Pos, Top, Msg) :-
    ladder(Pos, Top),
    format(string(Msg), '🪜 LADDER! Climbed from ~d to ~d', [Pos, Top]).

% Case C: Mine (Special Logic: We just mark it here, handling logic in loop)
resolve_move(Pos, Pos, '💣 BOOM! Hit a mine! Next turn skipped.') :-
    mine(Pos).

% Case D: Normal Square (No snake, ladder, or mine)
% The \+ means "NOT". So "If NOT snake, NOT ladder, NOT mine..."
resolve_move(Pos, Pos, 'Moved normally.') :-
    \+ snake(Pos, _),
    \+ ladder(Pos, _),
    \+ mine(Pos).


% --- THE GAME LOOP ---
% play(P1, P2, WhoseTurn, P1Skip, P2Skip, Mode)
% Mode is either 'ai' or 'friend'.

% 1. WIN CONDITIONS
play(P1, _, _, _, _, _) :- P1 >= 100, write('\n PLAYER 1 WINS! \n'), !.
play(_, P2, _, _, _, _) :- P2 >= 100, write('\n PLAYER 2 WINS! \n'), !.

% 2. PLAYER 1 TURN (Skip Logic)
play(P1, P2, 'p1', true, P2Skip, Mode) :-
    format('\n>>> Player 1 is recovering from a mine... Turn Skipped!~n', []),
    play(P1, P2, 'p2', false, P2Skip, Mode).

% 3. PLAYER 1 TURN (Normal Logic)
play(P1, P2, 'p1', false, P2Skip, Mode) :-
    write('\n[Player 1] Press ENTER to roll...'), get_char(_), nl,
    
    random_between(1, 6, Roll),
    TempPos is P1 + Roll,
    resolve_move(TempPos, FinalPos, Msg),
    
    format('Rolled ~d. ~s (Pos: ~d)~n', [Roll, Msg, FinalPos]),
    (mine(TempPos) -> NewSkip = true ; NewSkip = false),
    
    play(FinalPos, P2, 'p2', NewSkip, P2Skip, Mode).


% 4. PLAYER 2 TURN (Skip Logic - Works for both AI and Friend)
play(P1, P2, 'p2', P1Skip, true, Mode) :-
    format('\n>>> Player 2 is recovering from a mine... Turn Skipped!~n', []),
    play(P1, P2, 'p1', P1Skip, false, Mode).


% 5. PLAYER 2 TURN -> MODE: FRIEND (Human Logic)
% This rule matches ONLY if Mode == 'friend'
play(P1, P2, 'p2', P1Skip, false, 'friend') :-
    write('\n[Player 2] Press ENTER to roll...'), get_char(_), nl,
    
    random_between(1, 6, Roll),
    TempPos is P2 + Roll,
    resolve_move(TempPos, FinalPos, Msg),
    
    format('Rolled ~d. ~s (Pos: ~d)~n', [Roll, Msg, FinalPos]),
    (mine(TempPos) -> NewSkip = true ; NewSkip = false),
    
    play(P1, FinalPos, 'p1', P1Skip, NewSkip, 'friend').


% 6. PLAYER 2 TURN -> MODE: AI (Computer Logic)
% This rule matches ONLY if Mode == 'ai'
play(P1, P2, 'p2', P1Skip, false, 'ai') :-
    write('\n[Hurraira Bhatti (AI)] Rolling...'), nl,
    sleep(1), % UX Delay
    
    random_between(1, 6, Roll),
    TempPos is P2 + Roll,
    resolve_move(TempPos, FinalPos, Msg),
    
    format('AI Rolled ~d. ~s (Pos: ~d)~n', [Roll, Msg, FinalPos]),
    (mine(TempPos) -> NewSkip = true ; NewSkip = false),
    
    play(P1, FinalPos, 'p1', P1Skip, NewSkip, 'ai').

% --- Run ---
start_game :-
    write('Welcome to Prolog Snakes & Ladders!'), nl,
    write('1. Player vs AI'), nl,
    write('2. Player vs Friend'), nl,
    write('Enter choice (followed by a dot . ): '), 
    read(Choice), % Note: In Prolog, inputs end with a period so need to add when running.
    
    (Choice = 2 -> Mode = 'friend' ; Mode = 'ai'),
    
    format('~nStarting Game in Mode: ~w~n', [Mode]),
    % Start recursion: P1=1, P2=1, Turn=P1, Skips=False, Mode=Selected
    play(1, 1, 'p1', false, false, Mode).