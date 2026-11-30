
----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3824.26 | 0.124424 | 30.2338ms | 905 | 320 | 25.2324 | 225.684 | 0.480928 | 0.571095 | 1(Win) | true |
| simdjson (reflection) | 2355.13 | 0.13121 | 44.3412ms | 905 | 320 | 73.9863 | 366.466 | 0.057101 | 0.971053 | 2(Loss) | true |
| Glaze | 1065.74 | 0.0960042 | 90.8124ms | 905 | 160 | 96.7156 | 809.837 | 0.0138936 | 2.24477 | 3(Loss) | true |
