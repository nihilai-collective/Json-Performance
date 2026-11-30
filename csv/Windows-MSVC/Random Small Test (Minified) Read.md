
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 845.832 | 0.321646 | 591.09ms | 5094 | 2560 | 873666 | 5743.48 | 0.101235 | 2.90022 | 1(Win) | true |
| Jsonifier (two-stage) | 696.42 | 0.359945 | 728.119ms | 5094 | 1280 | 806970 | 6975.7 | 0.197841 | 3.52854 | 2(Loss) | true |
| Glaze | 559.458 | 0.41687 | 894.674ms | 5094 | 1280 | 1.67724e+06 | 8683.44 | 0.156793 | 4.40954 | 3(Loss) | true |
| simdjson (ondemand) | 474.416 | 0.152443 | 1057.69ms | 5094 | 30 | 7310.34 | 10240 | 0.292113 | 5.18927 | 4(Loss) | true |
