
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2039.62 | 0.112658 | 221.354ms | 4390 | 80 | 427.8 | 2052.65 | 0.0268018 | 1(Win) | true |
| Jsonifier (two-stage) | 1476.29 | 0.0710194 | 300.125ms | 4390 | 80 | 324.511 | 2835.91 | 0.0180751 | 2(Loss) | true |
| Glaze | 1121.29 | 0.199842 | 424.548ms | 4390 | 2560 | 142531 | 3733.77 | 0.377532 | 3(Loss) | true |
| simdjson (ondemand) | 901.766 | 0.144325 | 481.738ms | 4390 | 80 | 3591.83 | 4642.7 | 0.133902 | 4(Loss) | true |
