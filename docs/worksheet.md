# The bridge worksheet

Write this before revealing hints. Work in your own notes; there is no need
to produce polished prose.

1. **Restatement:** What is chosen? What is fixed? What exactly is optimized
   or counted? Is order meaningful? Are transitions directed?
2. **Tiny example:** Hand-solve 3-6 elements. Include a tie, a boundary, and a
   case that breaks the first idea. Draw transitions if the story has movement.
3. **Brute force:** What would I enumerate if the input were tiny? Give its
   time cost using the actual constraints. Do not jump straight to a template.
4. **Repeated work:** Which loop rescans the same range, state, or choice?
   Can sorting, preprocessing, or a different representation remove it?
5. **Key claim:** Write the equation, monotonicity, reachability condition,
   or exchange argument that makes the faster method legal.
6. **Invariant:** After each iteration, what exactly is known to be correct?
   How is it initialized and preserved? Why does termination give the answer?
7. **Complexity and implementation:** Include sorting, all traversals/queries,
   memory, and the largest sum/product. Use `long long` before multiplication.
8. **Tests:** Minimum input, equal values, extreme coordinates, no/all valid
   choices, disconnected graphs, and one tiny random case checked by brute force.

## When stuck

First distinguish **forgotten mechanics** from **an unknown model**.
If you can describe the operation you need but cannot remember how to implement
it, refresh that specific algorithm after your unaided attempt. Close the
reference and reconstruct a tiny example, its invariant, and its complexity.
If you cannot yet describe the needed operation, work through the questions
below before looking up techniques.

Do not ask "which algorithm is this?" Ask:
"What is my slow solution repeatedly recomputing?"
"Can I answer an easier decision question?"
"What information about the past actually matters?"
"Which choices can I exchange without making the answer worse?"

After a hint, record your exact pre-hint assumption and the new observation.
After reading a solution, close it and explain **why**, not merely its steps.
Reimplement tomorrow and again on the scheduled dates.

## Error taxonomy

- **Recall:** learned the tool before but forgot its mechanics or conditions ->
  use a short targeted refresher, implement a tiny example from memory, then
  return for a later unaided re-solve.
- **Recognition:** never found the useful model -> vary surface stories and
  practice naming states/choices before techniques.
- **Proof:** guessed a plausible method that is false -> invent a smallest
  counterexample and state the missing assumption.
- **Composition:** solved pieces but could not combine them -> explicitly
  define what each prefix/suffix/state returns.
- **Implementation:** model was right, code was wrong -> preserve the failing
  input and record the violated invariant, not just "off by one."
- **Contest management:** spent too long on one dead end -> rehearse switching
  and preserving correct partial solutions.

One transfer question per solved card is mandatory: what small change to the
problem would make this method invalid? This prevents memorizing story cues.
For Silver preparation, repair recurring gaps before adding optional topics.
Track independent solutions and actual judge evidence, not Gold readiness.
