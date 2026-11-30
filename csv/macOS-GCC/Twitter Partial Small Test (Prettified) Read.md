
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 4296.72 | 1.33944 | 96.1772ms | 3808 | 1280 | 164050 | 845.2 | 2.35675 | 1(Win) | true |
| simdjson (reflection) | 3869.75 | 0.590432 | 96.6881ms | 3808 | 4890 | 150134 | 938.457 | 2.30509 | 2(Loss) | true |
| simdjson (ondemand) | 3718.92 | 0.798193 | 99.6989ms | 3808 | 4890 | 297087 | 976.517 | 0.284185 | 3(Loss) | true |
| Jsonifier | 3565.98 | 1.05568 | 104.765ms | 3808 | 1280 | 147950 | 1018.4 | 1.31783 | 4(Loss) | true |
| Glaze | 2611.9 | 0.952814 | 138.93ms | 3808 | 2560 | 449299 | 1390.4 | 3.83869 | 5(Loss) | true |
