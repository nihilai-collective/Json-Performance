
----
### Github Events Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16511.8 | 0.292262 | 468.022ms | 78778 | 2560 | 452698 | 4550 | 0.105606 | 1(Win) | true |
| Glaze | 3957.09 | 0.236727 | 1902.91ms | 78778 | 1280 | 2.58562e+06 | 18985.8 | 0.894703 | 2(Loss) | true |
| simdjson (reflection) | 444.676 | 0.0920838 | 8784.15ms | 78778 | 640 | 1.54906e+07 | 168951 | 0.262062 | 3(Loss) | true |
