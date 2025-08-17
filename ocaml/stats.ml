
let read_ints_from_argv () =
  let args = Array.to_list Sys.argv |> List.tl in
  if args = [] then (
    prerr_endline ("Usage: " ^ Sys.argv.(0) ^ " <int1> <int2> ...");
    exit 1
  );
  try List.map int_of_string args with
  | Failure _ ->
      prerr_endline "All arguments must be integers.";
      exit 1

let mean lst =
  let sum = List.fold_left ( + ) 0 lst in
  (float_of_int sum) /. (float_of_int (List.length lst))

let median lst =
  let sorted = List.sort compare lst in
  let len = List.length sorted in
  if len mod 2 = 0 then
    let a = List.nth sorted (len/2 - 1) in
    let b = List.nth sorted (len/2) in
    (float_of_int (a + b)) /. 2.0
  else
    float_of_int (List.nth sorted (len/2))

let frequencies lst =
  List.fold_left
    (fun acc x ->
      let c = try List.assoc x acc with Not_found -> 0 in
      (x, c+1) :: (List.remove_assoc x acc))
    [] lst

let modes lst =
  let freq = frequencies lst in
  let max_count =
    List.fold_left (fun m (_,c) -> if c > m then c else m) 0 freq
  in
  let only_max = List.filter (fun (_,c) -> c = max_count) freq in
  List.map fst (List.sort compare only_max)

let () =
  let data = read_ints_from_argv () in
  Printf.printf "Count: %d\n" (List.length data);
  Printf.printf "Input: %s\n"
    (String.concat " " (List.map string_of_int data));
  Printf.printf "Mean: %.2f\n" (mean data);
  Printf.printf "Median: %.2f\n" (median data);
  let ms = modes data in
  Printf.printf "Mode(s): %s\n" (String.concat " " (List.map string_of_int ms))
