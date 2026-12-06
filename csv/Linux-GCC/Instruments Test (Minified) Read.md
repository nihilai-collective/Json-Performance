
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11048.8 | 0.0296948 | 1656.75ms | 108313 | 1280 | 9865.08 | 9348.99 | 0.00706911 | 0.467963 | 2.40687 | 0.163729 | 1.93233e-05 | 2.09174e-06 | 4.47199e-07 | 1(Win) | true |
| simdjson (stage-1) | 10241 | 0.0494955 | 1713.06ms | 108313 | 30 | 747.702 | 10086.4 | 0.0700121 | 0.495783 | 2.67105 | 0.109017 | 3.87765e-05 | 2.12348e-05 | 1.93883e-05 | 2(Loss) | true |
