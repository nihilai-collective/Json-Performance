
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1604.43 | 0.0981786 | 82.0349ms | 1313 | 40 | 23.4846 | 780.45 | 0.117592 | 1.48753 | 1(Win) | true |
| Glaze | 929.309 | 0.0673809 | 137.321ms | 1313 | 80 | 65.9437 | 1347.42 | 0.118604 | 2.60933 | 2(Loss) | true |
| simdjson (ondemand) | 348.98 | 0.045753 | 362.317ms | 1313 | 30 | 80.8517 | 3588.1 | 0.000928988 | 7.03826 | 3(Loss) | true |
