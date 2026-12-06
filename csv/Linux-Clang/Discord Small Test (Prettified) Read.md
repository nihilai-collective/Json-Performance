
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2488.23 | 0.118126 | 255.372ms | 6701 | 40 | 368.174 | 2568.32 | 0.21272 | 0.983682 | 1(Win) | true |
| Jsonifier (two-stage) | 2330.16 | 0.233323 | 280.666ms | 6701 | 40 | 1637.89 | 2742.55 | 0.359076 | 1.05187 | 2(Loss) | true |
| Glaze | 1806.27 | 0.126017 | 350.717ms | 6701 | 40 | 795.128 | 3538 | 0.0490159 | 1.36004 | 3(Loss) | true |
| simdjson (ondemand) | 1083.89 | 0.113876 | 599.806ms | 6701 | 4890 | 220437 | 5895.98 | 0.0990864 | 2.27386 | 4(Loss) | true |
