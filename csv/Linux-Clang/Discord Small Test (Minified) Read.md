
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2303.65 | 0.0603998 | 202.009ms | 4857 | 320 | 471.982 | 2010.72 | 0.137045 | 1.06042 | 1(Win) | true |
| Jsonifier (two-stage) | 1776.43 | 0.12543 | 259.026ms | 4857 | 160 | 1711.45 | 2607.47 | 0.0543814 | 1.37928 | 2(Loss) | true |
| Glaze | 1714.93 | 0.232312 | 315.887ms | 4857 | 2560 | 100792 | 2700.98 | 0.222657 | 1.42953 | 3(Loss) | true |
| simdjson (ondemand) | 785.435 | 0.110715 | 585.232ms | 4857 | 30 | 1278.93 | 5897.37 | 0.13096 | 3.13745 | 4(Loss) | true |
