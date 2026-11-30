
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 990.789 | 0.389457 | 167.937ms | 1691 | 2560 | 102869 | 1627.66 | 0.158646 | 2.4487 | 1(Win) | true |
| Glaze | 932.175 | 0.471963 | 181.067ms | 1691 | 40 | 2666.67 | 1730 | 0 | 2.6173 | 2(Loss) | true |
| Jsonifier (two-stage) | 829.133 | 0.409577 | 213.812ms | 1691 | 40 | 2538.46 | 1945 | 0.0856164 | 2.94134 | 3(Loss) | true |
| simdjson (ondemand) | 608.266 | 0.262113 | 270.808ms | 1691 | 4890 | 236150 | 2651.25 | 0.324652 | 4.02079 | 4(Loss) | true |
