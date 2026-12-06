
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3360.48 | 0.0590486 | 238.025ms | 7932 | 160 | 282.685 | 2251.03 | 0.0230503 | 1(Win) | true |
| Jsonifier (two-stage) | 2877.98 | 0.058081 | 276.332ms | 7932 | 160 | 372.886 | 2628.42 | 0.0662982 | 2(Loss) | true |
| Glaze | 2007.31 | 0.0566056 | 393.086ms | 7932 | 320 | 1456.14 | 3768.49 | 0.0275233 | 3(Loss) | true |
| simdjson (ondemand) | 1112.52 | 0.0593581 | 731.231ms | 7932 | 160 | 2606.34 | 6799.48 | 0.12247 | 4(Loss) | true |
