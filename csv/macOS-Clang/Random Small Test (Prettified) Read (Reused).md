
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2333.32 | 0.0425454 | 462.031ms | 8051 | 30 | 58.8 | 3290.6 | 0.283841 | 1(Win) | true |
| Jsonifier (two-stage) | 1978.55 | 0.0853721 | 460.621ms | 8051 | 30 | 329.275 | 3880.63 | 0.106398 | 2(Loss) | true |
| Glaze | 1362.89 | 0.221796 | 610.257ms | 8051 | 2560 | 399689 | 5633.63 | 0.465357 | 3(Loss) | true |
| simdjson (ondemand) | 1181.5 | 0.352427 | 763.592ms | 8051 | 30 | 15736 | 6498.57 | 0.0205131 | 4(Loss) | true |
