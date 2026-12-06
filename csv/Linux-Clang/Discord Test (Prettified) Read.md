
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2863.48 | 0.0628614 | 2848.89ms | 83958 | 4890 | 1.51081e+06 | 27961.9 | 0.0869795 | 0.863811 | 1(Win) | true |
| Jsonifier (two-stage) | 2714.85 | 0.0605707 | 2985.99ms | 83958 | 4890 | 1.56051e+06 | 29492.8 | 0.159722 | 0.911141 | 2(Loss) | true |
| Glaze | 1897.93 | 0.268008 | 4176.19ms | 83958 | 80 | 1.0227e+06 | 42187.3 | 0.143376 | 1.30363 | 3(Loss) | true |
| simdjson (ondemand) | 1186.15 | 0.174516 | 6670.49ms | 83958 | 160 | 2.22042e+06 | 67502.9 | 0.175912 | 2.08647 | 4(Loss) | true |
