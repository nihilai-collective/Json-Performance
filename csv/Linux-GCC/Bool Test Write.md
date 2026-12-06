
----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2527.55 | 0.162984 | 36.5916ms | 905 | 30 | 9.29195 | 341.467 | 0.00976086 | 0.908582 | 1(Win) | true |
| simdjson (reflection) | 262.1 | 0.0808262 | 333.438ms | 905 | 40 | 283.353 | 3292.93 | 0.0932949 | 9.37635 | 2(Loss) | true |
| Glaze | 209.245 | 0.0304725 | 437.819ms | 905 | 80 | 126.385 | 4124.71 | 0.128355 | 11.7598 | 3(Loss) | true |
