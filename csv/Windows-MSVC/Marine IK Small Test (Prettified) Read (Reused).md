
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2170.14 | 0.11587 | 932.22ms | 18245 | 640 | 55237.8 | 8017.81 | 0.0506941 | 1.39672 | 1(Win) | true |
| Jsonifier | 1832.12 | 0.0894762 | 1081.16ms | 18245 | 4890 | 353105 | 9497.08 | 0.0262606 | 1.65514 | 2(Loss) | true |
| simdjson (ondemand) | 1323.42 | 0.0678109 | 1423.67ms | 18245 | 4890 | 388688 | 13147.6 | 0.087351 | 2.29206 | 3(Loss) | true |
| Glaze | 1081.59 | 0.0678766 | 1734.1ms | 18245 | 1280 | 152621 | 16087.3 | 0.0626859 | 2.80613 | 4(Loss) | true |
