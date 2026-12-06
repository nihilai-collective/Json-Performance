
----
### Github Events Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1260.02 | 0.0398279 | 6220.85ms | 65103 | 1280 | 492982 | 49274.6 | 0.00271114 | 4.02044 | 14.7132 | 2.9283 | 0.0113478 | 1.55763e-05 | 5.8441e-06 | 1(Win) | true |
| simdjson (ondemand) | 604.002 | 0.0806451 | 5976.86ms | 65103 | 1280 | 8.79613e+06 | 102793 | 0.360963 | 8.45119 | 31.4174 | 5.54098 | 0.0457203 | 2.94965e-05 | 1.25402e-05 | 2(Loss) | true |
