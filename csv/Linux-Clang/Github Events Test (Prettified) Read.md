
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1497.05 | 0.049207 | 4909.51ms | 65103 | 1280 | 533083 | 41473 | 0.12108 | 3.39511 | 11.7275 | 2.28083 | 0.0105873 | 8.90536e-05 | 6.27491e-05 | 1(Win) | true |
| simdjson (ondemand) | 1189.08 | 0.029375 | 5958.65ms | 65103 | 4890 | 1.15039e+06 | 52214.4 | 0.0134759 | 4.26418 | 15.5718 | 2.85429 | 0.0178779 | 0.000122131 | 8.73714e-05 | 2(Loss) | true |
