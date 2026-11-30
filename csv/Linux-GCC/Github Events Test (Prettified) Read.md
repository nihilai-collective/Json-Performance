
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2323.96 | 0.0234497 | 3432.51ms | 65103 | 4890 | 191923 | 26716 | 0.121468 | 2.16105 | 7.62613 | 1.46327 | 0.000831399 | 4.08916e-05 | 2.43817e-05 | 1(Win) | true |
| simdjson (reflection) | 2147.2 | 0.0242539 | 3629.32ms | 65103 | 4890 | 240508 | 28915.3 | 0.102029 | 2.35504 | 9.10691 | 1.552 | 0.000819234 | 6.53738e-05 | 3.71097e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1938.17 | 0.0188868 | 3958.63ms | 65103 | 4890 | 178997 | 32033.8 | 0.0329173 | 2.59666 | 9.6009 | 1.62041 | 0.00109235 | 3.52187e-05 | 2.1206e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1813.81 | 0.0259295 | 4156ms | 65103 | 2560 | 201673 | 34230.2 | 0.155119 | 2.78733 | 9.30862 | 1.67733 | 0.000965693 | 7.04713e-05 | 4.72568e-05 | 4(Loss) | true |
| Glaze | 1797 | 0.0591142 | 4194ms | 65103 | 4890 | 2.03986e+06 | 34550.5 | 0.0208091 | 2.79999 | 10.8301 | 2.12844 | 0.00487611 | 5.83879e-05 | 3.47287e-05 | 5(Loss) | true |
