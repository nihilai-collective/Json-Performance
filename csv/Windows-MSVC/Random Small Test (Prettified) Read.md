
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1429.29 | 0.0606571 | 539.603ms | 8051 | 4890 | 51919.6 | 5371.92 | 0.0408909 | 2.11877 | 1(Win) | true |
| Jsonifier (two-stage) | 1263 | 0.148687 | 612.498ms | 8051 | 640 | 52290.5 | 6079.22 | 0.0693481 | 2.39754 | 2(Loss) | true |
| Glaze | 955.48 | 0.0692599 | 805.96ms | 8051 | 2560 | 79297.6 | 8035.78 | 0.045715 | 3.17217 | 3(Loss) | true |
| simdjson (ondemand) | 868.794 | 0.143686 | 888.582ms | 8051 | 1280 | 206398 | 8837.58 | 0.0114934 | 3.48849 | 4(Loss) | true |
