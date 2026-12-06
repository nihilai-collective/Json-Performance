
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1345.18 | 0.582979 | 692.698ms | 8051 | 640 | 708640 | 5707.81 | 0.0820569 | 1.82986 | 1(Win) | true |
| Jsonifier (two-stage) | 1264.27 | 0.314937 | 729.765ms | 8051 | 2560 | 936497 | 6073.09 | 0.000643211 | 1.94834 | 2(Loss) | true |
| Glaze | 1003.99 | 0.140363 | 920.261ms | 8051 | 40 | 4608.97 | 7647.5 | 0.163185 | 2.45411 | 3(Loss) | true |
| simdjson (ondemand) | 806.02 | 0.191136 | 1116.55ms | 8051 | 2560 | 848663 | 9525.86 | 0.741603 | 3.06152 | 4(Loss) | true |
