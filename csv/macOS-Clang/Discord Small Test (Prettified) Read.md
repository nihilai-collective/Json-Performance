
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 2062.48 | 0.240528 | 303.811ms | 6701 | 2560 | 142190 | 3098.49 | 6.372 | -(Win) | false |
| Jsonifier (two-stage) | 1992.34 | 0.0503895 | 338.689ms | 6701 | 320 | 835.952 | 3207.57 | 0.285785 | 2(Loss) | true |
| Glaze | 1529.15 | 0.178576 | 461.648ms | 6701 | 160 | 8911.34 | 4179.16 | 0.301505 | 3(Loss) | true |
| simdjson (ondemand) | 737.867 | 0.334009 | 818.309ms | 6701 | 2560 | 2.14229e+06 | 8660.87 | 0.032995 | 4(Loss) | true |
