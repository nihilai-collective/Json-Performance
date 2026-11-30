
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11184.9 | 0.0244784 | 1648.57ms | 108313 | 2560 | 13082.8 | 9235.24 | 0.0129286 | 0.461918 | 2.40686 | 0.163739 | 1.93017e-05 | 1.94027e-06 | 4.58019e-07 | 1(Win) | true |
| simdjson (stage-1) | 10581.8 | 0.0275419 | 1694.94ms | 108313 | 2560 | 18504 | 9761.56 | 0.0730331 | 0.484111 | 2.67105 | 0.109017 | 5.06057e-05 | 1.64815e-06 | 8.65547e-08 | 2(Loss) | true |
