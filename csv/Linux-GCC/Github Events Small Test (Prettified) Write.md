
----
### Github Events Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11331.2 | 0.0652798 | 741.409ms | 2866 | 160 | 3.96714 | 241.213 | 0.181705 | 0.527336 | 1.13119 | 0.182833 | 0.000348918 | 7.19644e-05 | 5.23378e-05 | 1(Win) | true |
| Glaze | 3604.24 | 0.884114 | 797.23ms | 2866 | 80 | 3596.1 | 758.337 | 0.0313087 | 1.51577 | 4.02652 | 0.670621 | 0.00275645 | 4.79763e-05 | 0 | 2(Loss) | true |
| simdjson (reflection) | 519.845 | 0.326309 | 1258.49ms | 2866 | 160 | 47095.7 | 5257.77 | 0.214666 | 9.96832 | 35.828 | 7.50349 | 0.00782013 | 6.32415e-05 | 4.36148e-06 | 3(Loss) | true |
