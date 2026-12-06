
----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16443.5 | 0.141723 | 29.6359ms | 4669 | 160 | 23.5646 | 270.788 | 0.0968456 | 0.136365 | 1(Win) | true |
| simdjson (reflection) | 10249.7 | 0.228989 | 46.0956ms | 4669 | 40 | 39.584 | 434.425 | 0.0134295 | 0.227302 | 2(Loss) | true |
| Glaze | 2249.23 | 0.112739 | 202.251ms | 4669 | 160 | 796.982 | 1979.66 | 0.108802 | 1.08652 | 3(Loss) | true |
