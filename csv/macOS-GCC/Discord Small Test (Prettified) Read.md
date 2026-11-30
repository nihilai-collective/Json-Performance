
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1771.12 | 0.513141 | 380.129ms | 6701 | 1280 | 438797 | 3608.2 | 0.016626 | 1(Win) | true |
| Jsonifier (two-stage) | 1546.46 | 0.597477 | 412.132ms | 6701 | 640 | 390145 | 4132.4 | 0.968175 | 2(Loss) | true |
| Glaze | 1310.83 | 0.326099 | 476.349ms | 6701 | 4890 | 1.23593e+06 | 4875.2 | 1.16838 | 3(Loss) | true |
| simdjson (reflection) | 1197.4 | 0.367135 | 558.578ms | 6701 | 4890 | 1.87743e+06 | 5337.05 | 0.025307 | 4(Loss) | true |
| simdjson (ondemand) | 1128.28 | 1.3463 | 590.441ms | 6701 | 80 | 465181 | 5664 | 0.673401 | 5(Loss) | true |
