
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 10089.5 | 0.144213 | 6030.24ms | 631514 | 640 | 4.74257e+06 | 59691.3 | 0.0916718 | 0.245224 | 1(Win) | true |
| Jsonifier | 10014.8 | 0.279663 | 6044.94ms | 631514 | 160 | 4.52553e+06 | 60136.7 | 0.179851 | 0.247071 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 8764.93 | 0.0620382 | 6899.49ms | 631514 | 2560 | 4.65188e+06 | 68712.3 | 0.243478 | 0.282309 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 8755.02 | 0.145288 | 6963.98ms | 631514 | 320 | 3.19638e+06 | 68790.1 | 0.0239963 | 0.282617 | 3(Tie) | true |
| Glaze | 3714.75 | 0.0464066 | 8282.13ms | 631514 | 2560 | 1.44913e+07 | 162126 | 0.145028 | 0.666368 | 5(Loss) | true |
