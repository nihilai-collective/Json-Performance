
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1833.99 | 0.105227 | 51.9188ms | 905 | 160 | 39.2352 | 470.6 | 0.322435 | 1.27313 | 1(Win) | true |
| Glaze | 1455.99 | 0.100342 | 62.8195ms | 905 | 80 | 28.3032 | 592.775 | 0.0210828 | 1.62588 | 2(Loss) | true |
| simdjson (ondemand) | 400.669 | 0.223912 | 220.471ms | 905 | 2560 | 59555.5 | 2154.09 | 0.171462 | 6.10248 | 3(Loss) | true |
