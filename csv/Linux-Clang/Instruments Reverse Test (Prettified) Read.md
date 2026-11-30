
----
### Instruments Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 993.013 | 0.0312955 | 9431.02ms | 183677 | 1280 | 3.90099e+06 | 176401 | 0.0122788 | 5.12053 | 23.8436 | 4.62034 | 0.00543939 | 6.54512e-05 | 5.44562e-05 | 1(Win) | true |
| simdjson (ondemand) | 418.292 | 0.0639375 | 5417.45ms | 183677 | 640 | 4.58819e+07 | 418770 | 0.24605 | 12.0838 | 58.5943 | 10.5193 | 0.0399766 | 4.72807e-05 | 3.74043e-05 | 2(Loss) | true |
