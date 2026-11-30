
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 4636.12 | 0.21985 | 89.936ms | 3808 | 160 | 474.523 | 783.325 | 0.20702 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 4605.62 | 0.495334 | 88.9131ms | 3808 | 80 | 1220.4 | 788.513 | 0.122214 | 1(Tie) | true |
| simdjson (ondemand) | 4080.05 | 0.242643 | 94.753ms | 3808 | 2560 | 11940.9 | 890.085 | 0.0097876 | 3(Loss) | true |
| Glaze | 2691.16 | 0.147112 | 140.456ms | 3808 | 2560 | 10089.1 | 1349.45 | 0.136178 | 4(Loss) | true |
