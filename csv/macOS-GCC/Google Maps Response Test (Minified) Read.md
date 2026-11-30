
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1636.66 | 0.195606 | 689.207ms | 11812 | 2560 | 464020 | 6882.8 | 0.195068 | 1(Win) | true |
| Jsonifier (two-stage) | 1292.78 | 0.614944 | 930.452ms | 11812 | 80 | 229697 | 8713.6 | 0.110294 | 2(Loss) | true |
| simdjson (reflection) | 1102.04 | 0.353729 | 1060.13ms | 11812 | 1280 | 1.67342e+06 | 10221.8 | 0.422788 | 3(Loss) | true |
| Glaze | 966.305 | 0.8478 | 1143.8ms | 11812 | 160 | 1.56288e+06 | 11657.6 | 0.942089 | 4(Loss) | true |
| simdjson (ondemand) | 705.255 | 0.170201 | 1585.86ms | 11812 | 4890 | 3.61399e+06 | 15972.7 | 0.290539 | 5(Loss) | true |
