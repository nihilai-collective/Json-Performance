
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1385.18 | 0.0253641 | 4611.14ms | 56369 | 2560 | 248053 | 38809 | 0.0288595 | 3.64709 | 15.6267 | 2.97052 | 0.00744253 | 2.30277e-05 | 6.97136e-06 | 1(Win) | true |
| simdjson (ondemand) | 1229.58 | 0.0181594 | 5117.49ms | 56369 | 4890 | 308230 | 43720.2 | 0.1121 | 4.13296 | 16.9698 | 2.84328 | 0.00950717 | 3.65181e-05 | 1.27229e-05 | 2(Loss) | true |
