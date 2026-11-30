
----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18249.6 | 0.0725468 | 1231.87ms | 94370 | 640 | 8191.77 | 4931.52 | 0.0431033 | 0.279144 | 0.85986 | 0.132182 | 0.000160936 | 4.90092e-06 | 1.87096e-06 | 1(Win) | true |
| Glaze | 6000.71 | 0.141547 | 2253.54ms | 94370 | 640 | 288433 | 14997.9 | 0.0329216 | 0.84041 | 3.65734 | 0.618163 | 0.00034174 | 5.89435e-06 | 1.57293e-06 | 2(Loss) | true |
| simdjson (reflection) | 522.905 | 0.167431 | 9174.67ms | 94370 | 2560 | 2.12587e+08 | 172112 | 0.262705 | 9.50209 | 38.7932 | 7.53339 | 0.0223265 | 0.00355583 | 0.000230112 | 3(Loss) | true |
