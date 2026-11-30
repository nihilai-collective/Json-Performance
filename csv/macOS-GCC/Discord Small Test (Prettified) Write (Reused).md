
----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13763.1 | 1.94487 | 55.166ms | 7376 | 2560 | 252949 | 511.1 | 0.641524 | 1(Win) | true |
| Glaze | 2457.57 | 0.321621 | 295.061ms | 7376 | 2560 | 216949 | 2862.3 | 2.11012 | 2(Loss) | true |
| simdjson (reflection) | 301.467 | 1.07508 | 2215.24ms | 7376 | 320 | 2.0137e+07 | 23333.6 | 1.63426 | 3(Loss) | true |
