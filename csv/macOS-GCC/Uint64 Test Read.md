
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 1098.16 | 0.546452 | 117.247ms | 1213 | 2560 | 84826.4 | 1053.4 | 5.84555 | -(Win) | false |
| Glaze | 791.466 | 2.00523 | 158.488ms | 1213 | 320 | 274876 | 1461.6 | 0.384615 | 2(Loss) | true |
| simdjson (reflection) | 647.817 | 0.677146 | 186.509ms | 1213 | 2560 | 374302 | 1785.7 | 2.04 | 3(Loss) | true |
| simdjson (ondemand) | 248.883 | 0.493638 | 469.272ms | 1213 | 1280 | 673845 | 4648 | 1.46697 | 4(Loss) | true |
