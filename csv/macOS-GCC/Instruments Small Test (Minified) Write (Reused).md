
----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13984.6 | 2.9043 | 35.0858ms | 4669 | 2560 | 218912 | 318.4 | 4.32503 | 1(Win) | true |
| simdjson (reflection) | 9087.15 | 4.05389 | 52.4321ms | 4669 | 640 | 252531 | 490 | 0.2443 | 2(Loss) | true |
| Glaze | 2180.56 | 0.441263 | 215.806ms | 4669 | 640 | 51962 | 2042 | 0.370804 | 3(Loss) | true |
