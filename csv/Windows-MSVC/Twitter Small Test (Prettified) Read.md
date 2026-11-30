
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1819.49 | 0.143811 | 203.059ms | 3808 | 640 | 5272.99 | 1995.94 | 0.140713 | 1.65607 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1809.01 | 0.17622 | 203.969ms | 3808 | 1280 | 16018.8 | 2007.5 | 0.27316 | 1.66431 | 2(Tie) | true |
| Glaze STATISTICAL TIE | 1807.46 | 0.214775 | 204.164ms | 3808 | 640 | 11918 | 2009.22 | 0.364172 | 1.66522 | 2(Tie) | true |
| Jsonifier (two-stage) | 1713.59 | 0.0764223 | 215.268ms | 3808 | 4890 | 12827.1 | 2119.28 | 0.232297 | 1.75781 | 4(Loss) | true |
