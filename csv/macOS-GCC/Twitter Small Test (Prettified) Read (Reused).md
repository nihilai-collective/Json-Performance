
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3109.51 | 0.664701 | 135.096ms | 3808 | 2560 | 154278 | 1167.9 | 0.756288 | 1(Win) | true |
| Jsonifier (two-stage) | 2696.06 | 0.725053 | 149.818ms | 3808 | 2560 | 244182 | 1347 | 0.133452 | 2(Loss) | true |
| Glaze | 2608.34 | 0.712982 | 155.516ms | 3808 | 2560 | 252268 | 1392.3 | 0.578406 | 3(Loss) | true |
| simdjson (reflection) | 1997.25 | 0.43605 | 201.148ms | 3808 | 2560 | 160933 | 1818.3 | 1.16861 | 4(Loss) | true |
| simdjson (ondemand) | 1574.1 | 0.304491 | 246.746ms | 3808 | 4890 | 241317 | 2307.09 | 0.108731 | 5(Loss) | true |
