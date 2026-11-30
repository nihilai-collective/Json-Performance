
----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15228.2 | 3.39089 | 64.1651ms | 9255 | 640 | 247209 | 579.6 | 1.29428 | 1(Win) | true |
| Glaze | 2016.14 | 0.582815 | 457.504ms | 9255 | 1280 | 833265 | 4377.8 | 0.640036 | 2(Loss) | true |
| simdjson (reflection) | 304.96 | 0.377355 | 2831.35ms | 9255 | 4890 | 5.83276e+07 | 28942.3 | 0.535116 | 3(Loss) | true |
