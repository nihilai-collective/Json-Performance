
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1880.46 | 2.19103 | 362.346ms | 6701 | 40 | 221772 | 3398.4 | 0.18797 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1851.7 | 0.439971 | 352.409ms | 6701 | 1280 | 295120 | 3451.2 | 0.023175 | 1(Tie) | true |
| Glaze | 1561.11 | 0.247868 | 424.582ms | 6701 | 1280 | 131784 | 4093.6 | 0.0391007 | 3(Loss) | true |
| simdjson (reflection) | 1426.21 | 0.548733 | 451.334ms | 6701 | 1280 | 773826 | 4480.8 | 0.0356952 | 4(Loss) | true |
| simdjson (ondemand) | 1295.68 | 0.122531 | 498.3ms | 6701 | 4890 | 178603 | 4932.21 | 0.0855178 | 5(Loss) | true |
