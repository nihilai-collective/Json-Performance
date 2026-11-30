
----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11526.2 | 0.192007 | 41.5729ms | 4669 | 80 | 44.015 | 386.312 | 0.067904 | 0.199676 | 1(Win) | true |
| simdjson (reflection) | 8435.35 | 0.127294 | 55.9105ms | 4669 | 80 | 36.1201 | 527.862 | 0.29212 | 0.278277 | 2(Loss) | true |
| Glaze | 1968.46 | 0.223676 | 230.576ms | 4669 | 2560 | 65535.3 | 2262.03 | 0.0377466 | 1.24239 | 3(Loss) | true |
