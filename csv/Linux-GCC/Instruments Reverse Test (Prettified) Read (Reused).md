
----
### Instruments Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1052.99 | 0.0298438 | 8970.46ms | 183677 | 1280 | 3.15487e+06 | 166353 | 0.0146434 | 4.81584 | 22.6233 | 4.44161 | 0.00495561 | 9.29791e-06 | 5.75909e-06 | 1(Win) | true |
| simdjson (ondemand) | 433.473 | 0.131317 | 5298.61ms | 183677 | 40 | 1.12639e+07 | 404104 | 0.0133049 | 11.8445 | 52.8651 | 10.6245 | 0.0513427 | 2.6405e-05 | 1.83746e-05 | 2(Loss) | true |
