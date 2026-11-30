
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 856.976 | 0.198819 | 534.269ms | 4630 | 30 | 3148.19 | 5152.43 | 0.039448 | 2.87365 | 1(Win) | true |
| Jsonifier (two-stage) | 752.906 | 0.265017 | 589.239ms | 4630 | 2560 | 618396 | 5864.63 | 0.0371005 | 3.27274 | 2(Loss) | true |
| Glaze | 715.076 | 0.25806 | 623.38ms | 4630 | 1280 | 325019 | 6174.89 | 0.0794044 | 3.44683 | 3(Loss) | true |
| simdjson (ondemand) | 698.398 | 0.202419 | 633.651ms | 4630 | 1280 | 209638 | 6322.35 | 0.0444554 | 3.52889 | 4(Loss) | true |
