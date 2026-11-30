
----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11704.1 | 0.154715 | 6426.21ms | 1439562 | 640 | 2.10778e+07 | 117298 | 0.0411168 | 0.429098 | 1.43654 | 0.219934 | 0.000694192 | 0.0176739 | 5.21969e-06 | 1(Win) | true |
| Glaze | 5187.44 | 0.13731 | 6961.84ms | 1439584 | 640 | 8.45186e+07 | 264657 | 0.15509 | 0.964175 | 3.07317 | 0.528542 | 0.000999906 | 0.0629569 | 1.26816e-05 | 2(Loss) | true |
