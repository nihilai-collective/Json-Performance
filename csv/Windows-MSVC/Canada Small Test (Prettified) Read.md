
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1383.65 | 0.138758 | 802.579ms | 11579 | 2560 | 313941 | 7980.78 | 0.214898 | 2.19104 | 1(Win) | true |
| Jsonifier | 1353.61 | 0.11576 | 818.215ms | 11579 | 4890 | 436093 | 8157.89 | 0.0215893 | 2.23998 | 2(Loss) | true |
| simdjson (ondemand) | 855.683 | 0.0802598 | 1299.3ms | 11579 | 80 | 8582.28 | 12905 | 0.0775494 | 3.54537 | 3(Loss) | true |
| Glaze | 749.874 | 0.116784 | 1473.13ms | 11579 | 2560 | 757131 | 14725.9 | 0.196681 | 4.04754 | 4(Loss) | true |
