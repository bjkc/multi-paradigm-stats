(* Mean using fold_left to accumulate the sum purely *)
let mean lst =
  let sum = List.fold_left ( + ) 0 lst in
  let len = List.length lst in
  float_of_int sum /. float_of_int len

(* Median using immutable sorting *)
let median lst =
  let sorted = List.sort compare lst in
  let len = List.length sorted in
  if len mod 2 = 1 then
    float_of_int (List.nth sorted (len / 2))
  else
    let mid1 = float_of_int (List.nth sorted ((len / 2) - 1)) in
    let mid2 = float_of_int (List.nth sorted (len / 2)) in
    (mid1 +. mid2) /. 2.0

(* Mode using recursive counting and higher-order filtering *)
let mode lst =
  let sorted = List.sort compare lst in
  let count_freqs acc x =
    match acc with
    | (v, count) :: tail when v = x -> (v, count + 1) :: tail
    | _ -> (x, 1) :: acc
  in
  let freqs = List.fold_left count_freqs [] sorted in
  let max_freq = List.fold_left (fun acc (_, c) -> max acc c) 0 freqs in
  let modes = List.filter (fun (_, c) -> c = max_freq) freqs in
  fst (List.hd modes)

let () =
  let data = [4; 1; 2; 2; 3; 5; 2; 4] in
  Printf.printf "Data: [4; 1; 2; 2; 3; 5; 2; 4]\n";
  Printf.printf "Mean: %.2f\n" (mean data);
  Printf.printf "Median: %.2f\n" (median data);
  Printf.printf "Mode: %d\n" (mode data)
