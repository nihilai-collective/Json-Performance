
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2275.11 | 0.482627 | 113.723ms | 2158 | 4890 | 93203.5 | 904.586 | 0.0678651 | 1(Win) | true |
| Glaze | 2182.89 | 0.72441 | 116.751ms | 2158 | 1280 | 59706 | 942.8 | 0.212585 | 2(Loss) | true |
| Jsonifier (two-stage) | 2018.27 | 0.997132 | 124.879ms | 2158 | 2560 | 264661 | 1019.7 | 0.403702 | 3(Loss) | true |
| simdjson (ondemand) | 1879.82 | 0.772788 | 139.228ms | 2158 | 1280 | 91622.1 | 1094.8 | 1.48313 | 4(Loss) | true |
| simdjson (reflection) | 1703.24 | 0.723444 | 143.11ms | 2158 | 2560 | 195614 | 1208.3 | 0.518689 | 5(Loss) | true |
