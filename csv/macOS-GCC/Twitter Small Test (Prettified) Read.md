
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2611.59 | 0.521007 | 141.306ms | 3808 | 4890 | 256672 | 1390.57 | 0.503532 | 1(Win) | true |
| Jsonifier (two-stage) | 2321.74 | 0.47629 | 159.939ms | 3808 | 4890 | 271404 | 1564.17 | 0.524758 | 2(Loss) | true |
| Glaze | 2254.44 | 0.46222 | 168.862ms | 3808 | 4890 | 271096 | 1610.86 | 0.354881 | 3(Loss) | true |
| simdjson (reflection) | 1512.16 | 0.446923 | 240.967ms | 3808 | 2560 | 294922 | 2401.6 | 2.43744 | 4(Loss) | true |
| simdjson (ondemand) | 1484.22 | 0.817028 | 269.37ms | 3808 | 640 | 255771 | 2446.8 | 0.407034 | 5(Loss) | true |
