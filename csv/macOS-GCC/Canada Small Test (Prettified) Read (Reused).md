
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1612.55 | 0.151736 | 798.927ms | 11579 | 2560 | 276396 | 6847.9 | 0.106716 | 1(Win) | true |
| simdjson (reflection) | 1533.24 | 1.04688 | 970.737ms | 11579 | 30 | 170544 | 7202.13 | 0.118624 | 2(Loss) | true |
| Jsonifier (two-stage) | 1275.21 | 0.531001 | 936.132ms | 11579 | 1280 | 2.7063e+06 | 8659.4 | 0.159619 | 3(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1160.47 | 0.442715 | 1074.6ms | 11579 | 640 | 1.1358e+06 | 9515.6 | 0.0126093 | 4(Tie) | true |
| Glaze STATISTICAL TIE | 1149.25 | 1.48827 | 1115.34ms | 11579 | 30 | 613477 | 9608.53 | 0 | 4(Tie) | true |
