
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2098.66 | 0.166187 | 81.0582ms | 1691 | 160 | 260.925 | 768.425 | 0.0308978 | 1.13696 | 1(Win) | true |
| Glaze | 1943.2 | 0.137369 | 87.7886ms | 1691 | 30 | 38.9897 | 829.9 | 0.0401494 | 1.23105 | 2(Loss) | true |
| simdjson (reflection) | 1744.6 | 0.179701 | 94.7245ms | 1691 | 80 | 220.744 | 924.375 | 0.292945 | 1.37759 | 3(Loss) | true |
| Jsonifier (two-stage) | 1534.63 | 0.104012 | 108.056ms | 1691 | 160 | 191.147 | 1050.85 | 0.0952517 | 1.57009 | 4(Loss) | true |
| simdjson (ondemand) | 1228.7 | 0.252112 | 134.334ms | 1691 | 4890 | 53542.1 | 1312.5 | 0.0235333 | 1.9711 | 5(Loss) | true |
