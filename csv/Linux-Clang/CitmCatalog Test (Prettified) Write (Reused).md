
----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11703.4 | 0.0922579 | 6436.72ms | 1439562 | 1280 | 1.49917e+07 | 117305 | 0.0399785 | 0.429697 | 1.4363 | 0.219884 | 0.000694481 | 0.0175307 | 5.71843e-06 | 1(Win) | true |
| Glaze | 6885.11 | 0.154446 | 5327.66ms | 1439584 | 320 | 3.03498e+07 | 199400 | 0.171892 | 0.726999 | 3.06771 | 0.527269 | 0.000996028 | 0.0184755 | 1.56208e-05 | 2(Loss) | true |
