
----
### Github Events Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 910.566 | 0.0710858 | 896.531ms | 1691 | 160 | 253.601 | 1771.06 | 0.137466 | 5.78672 | 20.6156 | 4.00177 | 0.00263897 | 8.50089e-05 | 3.69604e-06 | 1(Win) | true |
| simdjson (ondemand) | 711.312 | 0.0666018 | 944.89ms | 1691 | 2560 | 5836.85 | 2267.17 | 0.0158193 | 7.37866 | 27.8332 | 5.45535 | 0.00314071 | 0.000352972 | 0.000179258 | 2(Loss) | true |
