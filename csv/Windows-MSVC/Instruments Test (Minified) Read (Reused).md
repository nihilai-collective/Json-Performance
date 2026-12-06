
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1675.4 | 0.283225 | 6747.99ms | 108313 | 320 | 9.75748e+06 | 61654.1 | 0.612066 | 1.47697 | 1(Win) | true |
| Jsonifier (two-stage) | 1192.79 | 0.402533 | 9294.89ms | 108313 | 30 | 3.64552e+06 | 86600 | 0.011546 | 2.07501 | 2(Loss) | true |
| Glaze | 977.996 | 0.247357 | 5587.91ms | 108313 | 160 | 1.09208e+07 | 105619 | 0.0230835 | 2.53086 | 3(Loss) | true |
| simdjson (ondemand) | 852.908 | 0.290431 | 6362.22ms | 108313 | 640 | 7.91814e+07 | 121110 | 0.240293 | 2.90209 | 4(Loss) | true |
