
----
### Instruments Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1027.94 | 0.0274063 | 9182.52ms | 183677 | 1280 | 2.79181e+06 | 170407 | 0.0433292 | 4.9232 | 23.4202 | 4.52326 | 0.00500329 | 2.56394e-05 | 2.05907e-05 | 1(Win) | true |
| simdjson (ondemand) | 426.022 | 0.0484079 | 5353.33ms | 183677 | 640 | 2.53547e+07 | 411171 | 0.116351 | 11.884 | 58.1738 | 10.4228 | 0.0392093 | 3.93864e-05 | 2.50269e-05 | 2(Loss) | true |
