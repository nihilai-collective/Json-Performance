
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2012.64 | 0.120914 | 9010.94ms | 183677 | 1280 | 1.41755e+07 | 87034.1 | 0.21103 | 1.22971 | 1(Win) | true |
| Jsonifier (two-stage) | 1888.71 | 0.357228 | 9729.73ms | 183677 | 160 | 1.75627e+07 | 92745 | 0.203102 | 1.31044 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1406.68 | 0.611645 | 6813.7ms | 183677 | 160 | 9.28189e+07 | 124526 | 0.4651 | 1.75963 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1404.86 | 0.095179 | 6628.12ms | 183677 | 2560 | 3.60548e+07 | 124687 | 0.809101 | 1.7619 | 3(Tie) | true |
