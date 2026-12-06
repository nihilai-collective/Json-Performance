
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 4550.61 | 0.0762022 | 83.3342ms | 3808 | 640 | 236.685 | 798.045 | 0.147214 | 1(Win) | true |
| Jsonifier | 4541.54 | 0.0615809 | 83.2498ms | 3808 | 1280 | 310.378 | 799.639 | 0.0277546 | 2(Loss) | true |
| simdjson (ondemand) | 4277.56 | 0.0693187 | 88.3192ms | 3808 | 1280 | 443.315 | 848.986 | 0.0233789 | 3(Loss) | true |
| Glaze | 2604.62 | 0.141166 | 144.63ms | 3808 | 2560 | 9917.66 | 1394.29 | 0.00389438 | 4(Loss) | true |
