#ifndef BHA_RUN_H
 #define BHA_RUN_H

#define BHARUN_OBJ "<BhaRun\
 xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\"\
 xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\"\
 xmlns:def=\"http://www.energistics.org/energyml/data/witsmlv2\"\
 xmlns:abc=\"http://www.energistics.org/energyml/data/commonv2\"\
 uuid=\"123e4567-e89b-12d3-a456-426614174000\" schemaVersion=\"2.1\" objectVersion=\"2.11\">\
 <abc:Aliases authority=\"abc test\">\
  <Identifier>identifier</Identifier>\
  <IdentifierKind>identifier kind test</IdentifierKind>\
  <Description>description test</Description>\
  <EffectiveDateTime>2025-12-30T00:11:44Z</EffectiveDateTime>\
  <TerminationDateTime>2025-12-30T00:09:34Z</TerminationDateTime>\
 </abc:Aliases>\
 <Aliases authority=\"ABC\">\
  <Identifier>IDENTIFIER</Identifier>\
  <IdentifierKind>identifier KIND TEST</IdentifierKind>\
  <Description>DESCRIPTION TEST</Description>\
  <EffectiveDateTime>2025-12-30T20:10:34Z</EffectiveDateTime>\
  <TerminationDateTime>2024-12-30T01:01:38Z</TerminationDateTime>\
 </Aliases>\
 <abc:Citation>\
  <abc:Title>Citation Title</abc:Title>\
  <abc:Originator>a</abc:Originator>\
  <abc:Creation>2025-12-30T14:19:54Z</abc:Creation>\
  <abc:Format>b</abc:Format>\
  <abc:Editor>EDITOR IN CITATION</abc:Editor>\
  <abc:LastUpdate>2025-12-30T08:32:34Z</abc:LastUpdate>\
  <abc:Description>Description in Citation</abc:Description>\
  <abc:EditorHistory>Editor History 1</abc:EditorHistory>\
  <abc:EditorHistory>Editor History 2</abc:EditorHistory>\
  <EditorHistory>Editor History 3</EditorHistory>\
  <abc:DescriptiveKeywords>Key DescriptiveKeywords in @123</abc:DescriptiveKeywords>\
 </abc:Citation>\
 <Existence>Existence test</Existence>\
 <ObjectVersionReason>Object version reason</ObjectVersionReason>\
 <BusinessActivityHistory>Business Activity History 1</BusinessActivityHistory>\
 <BusinessActivityHistory>Business Activity History 2</BusinessActivityHistory>\
 <ExtensionNameValue>\
  <Name>Name in Extension</Name>\
  <Value uom=\"uom test\">test 1 in Value</Value>\
  <MeasureClass>mass</MeasureClass>\
  <DTim>2025-12-30T09:19:34Z</DTim>\
  <Description>Descrição (UTF-8 in Portuguese)</Description>\
 </ExtensionNameValue>\
 <ExtensionNameValue>\
  <Name>#### Name in Extension 1 ####</Name>\
  <Value uom=\"uom test2\">test 2 in Value</Value>\
  <MeasureClass>length per mass</MeasureClass>\
  <DTim>2025-07-27T09:19:44Z</DTim>\
  <Description>Description 2</Description>\
 </ExtensionNameValue>\
 <ExtensionNameValue>\
  <Name>#### Name in Extension 2 ####</Name>\
  <Value uom=\"uom test3\">test 3 in Value</Value>\
  <MeasureClass>unitless</MeasureClass>\
  <DTim>2025-10-30T19:21:54Z</DTim>\
  <Description>Description in this Extension Name Value</Description>\
 </ExtensionNameValue>\
 <OSDUIntegration>\
  <LineageAssertions>\
   <ID>601</ID>\
   <LineageRelationshipKind>direct</LineageRelationshipKind>\
  </LineageAssertions>\
  <LineageAssertions>\
   <ID>602ID</ID>\
   <LineageRelationshipKind>indirect</LineageRelationshipKind>\
  </LineageAssertions>\
  <LineageAssertions>\
   <ID>603ID</ID>\
   <LineageRelationshipKind>reference</LineageRelationshipKind>\
  </LineageAssertions>\
  <OwnerGroup>ownerGroup1</OwnerGroup>\
  <OwnerGroup>ownerGroup2</OwnerGroup>\
  <ViewerGroup>ViewerGroup1</ViewerGroup>\
  <ViewerGroup>ViewerGroup2</ViewerGroup>\
  <LegalTags>LegalTag1</LegalTags>\
  <LegalTags>LegalTag2</LegalTags>\
  <OSDUGeoJSON>{\"test\":123}</OSDUGeoJSON>\
  <WGS84Latitude uom=\"0.001 seca\">-1.234</WGS84Latitude>\
  <WGS84Longitude uom=\"urad\">5.678E4</WGS84Longitude>\
  <WGS84LocationMetadata>\
   <SpatialLocationCoordinatesDate>2025-09-30T00:09:34Z</SpatialLocationCoordinatesDate>\
   <QuantitativeAccuracyBand>g</QuantitativeAccuracyBand>\
   <QualitativeSpatialAccuracyType>h</QualitativeSpatialAccuracyType>\
   <CoordinateQualityCheckPerformedBy>i</CoordinateQualityCheckPerformedBy>\
   <CoordinateQualityCheckDateTime>2025-11-30T10:09:34Z</CoordinateQualityCheckDateTime>\
   <CoordinateQualityCheckRemark>j</CoordinateQualityCheckRemark>\
   <CoordinateQualityCheckRemark>k</CoordinateQualityCheckRemark>\
   <AppliedOperation>l</AppliedOperation>\
   <AppliedOperation>m</AppliedOperation>\
   <AppliedOperation>n</AppliedOperation>\
  </WGS84LocationMetadata>\
  <Field>Field</Field>\
  <Country>Brazil</Country>\
  <State>Rio de Janeiro</State>\
  <County>County field</County>\
  <City>Duque de Caxias</City>\
  <Region>ABC</Region>\
  <District>Nova Campinas</District>\
  <Block>Block field</Block>\
  <Prospect>Prospect field</Prospect>\
  <Play>Play field</Play>\
  <Basin>basin field</Basin>\
 </OSDUIntegration>\
 <CustomData>\
 	<b>Custom data Test 1 as string</b>\
<c atr=\"mycustomattr\">\
 <d>Complex Custom Data</d>\
</c>\
 </CustomData>\
 <ExtensionNameValue>\
  <Name>q</Name>\
  <Value uom=\"\">r</Value>\
  <MeasureClass>absorbed dose</MeasureClass>\
  <DTim>2025-10-30T00:09:34Z</DTim>\
  <Index>1600</Index>\
  <Description>s</Description>\
 </ExtensionNameValue>\
 <DTimStart>2025-12-30T20:09:34Z</DTimStart>\
 <DTimStop>2025-12-30T00:17:36Z</DTimStop>\
 <DTimStartDrilling>2025-08-30T01:09:34Z</DTimStartDrilling>\
 <DTimStopDrilling>2025-06-30T00:09:34Z</DTimStopDrilling>\
 <PlanDogleg uom=\"0.01 dega/ft\">7.0</PlanDogleg>\
 <ActDogleg uom=\"rev/m\">87.0</ActDogleg>\
 <ActDoglegMx uom=\"1/30 dega/m\">1.06</ActDoglegMx>\
 <BhaRunStatus>plan</BhaRunStatus>\
 <NumBitRun>-2</NumBitRun>\
 <NumStringRun>1234567890</NumStringRun>\
 <ReasonTrip>aa</ReasonTrip>\
 <ObjectiveBha>bb</ObjectiveBha>\
 <DrillingParams uid=\"required string 64 A\">\
  <ETimOpBit uom=\"wk\">-.89</ETimOpBit>\
  <MdHoleStart>\
   <MeasuredDepth uom=\"ua\">150.</MeasuredDepth>\
   <Datum>\
<Uuid>123e4567-e89b-12d3-a456-426614174001</Uuid>\
<ObjectVersion>t</ObjectVersion>\
<QualifiedType>witsml21.BhaRun123</QualifiedType>\
<Title>v</Title>\
<EnergisticsUri>http://www.example.com/schema/anyURI</EnergisticsUri>\
<LocatorUrl>http://www.example.com/schema/anyURIB</LocatorUrl>\
<LocatorUrl>http://www.example.com/schema/anyURIC</LocatorUrl>\
<ExtensionNameValue>\
 <Name>w</Name>\
 <Value uom=\"testUom1\">x</Value>\
 <Description>y</Description>\
</ExtensionNameValue>\
<ExtensionNameValue>\
 <Name>w A</Name>\
 <Value uom=\"abc\">xyz</Value>\
 <Description>description in datum extension name value</Description>\
</ExtensionNameValue>\
   </Datum>\
  </MdHoleStart>\
  <MdHoleStop>\
   <MeasuredDepth uom=\"\">69.8159</MeasuredDepth>\
   <Datum>\
<Uuid>123e4567-e89b-12d3-a456-426614174002</Uuid>\
<ObjectVersion>z</ObjectVersion>\
<QualifiedType>custom21.ABC123</QualifiedType>\
<Title>B</Title>\
<EnergisticsUri>http://www.example.com/schema/anyURI</EnergisticsUri>\
<LocatorUrl>http://www.example.com/schema/anyURI</LocatorUrl>\
<ExtensionNameValue>\
 <Name>C</Name>\
 <Value uom=\"\">D</Value>\
 <Description>E</Description>\
</ExtensionNameValue>\
   </Datum>\
  </MdHoleStop>\
  <HkldRot uom=\"10 kN\">6.81</HkldRot>\
  <OverPull uom=\"tonf[UK]\">17.001</OverPull>\
  <SlackOff uom=\"N\">0.0</SlackOff>\
  <HkldUp uom=\"mN\">nan</HkldUp>\
  <HkldDn uom=\"pdl\">inf</HkldDn>\
  <TqOnBotAv uom=\"pdl.ft\">-inf</TqOnBotAv>\
  <TqOnBotMx uom=\"J\">-0.0</TqOnBotMx>\
  <TqOnBotMn uom=\"N.m\">1.0</TqOnBotMn>\
  <TqOffBotAv uom=\"dN.m\">-1.0</TqOffBotAv>\
  <TqDhAv uom=\"tonf[US].ft\">180</TqDhAv>\
  <WtAboveJar uom=\"uN\">1892.1187</WtAboveJar>\
  <WtBelowJar uom=\"cN\">-180.01</WtBelowJar>\
  <WtMud uom=\"MN\">12.0</WtMud>\
  <FlowratePumpAv uom=\"any uom here 1 (required)\">16</FlowratePumpAv>\
  <FlowratePumpMx uom=\"any uom here 2 (required)\">17.0</FlowratePumpMx>\
  <FlowratePumpMn uom=\"any uom here 3 (required)\">018.181</FlowratePumpMn>\
  <VelNozzleAv uom=\"1000 ft/h\">2.0</VelNozzleAv>\
  <PowBit uom=\"kW\">5</PowBit>\
  <PresDropBit uom=\"any uom here 4 (required)\">160.09</PresDropBit>\
  <CTimHold uom=\"1/2 ms\">00.80</CTimHold>\
  <CTimSteering uom=\"Ga[t]\">-0.182</CTimSteering>\
  <CTimDrillRot uom=\"min\">129.6</CTimDrillRot>\
  <CTimDrillSlid uom=\"na\">1726.177</CTimDrillSlid>\
  <CTimCirc uom=\"wk\">1889.0008</CTimCirc>\
  <CTimReam uom=\"us\">17799.176</CTimReam>\
  <DistDrillRot uom=\"yd[US]\">0.6</DistDrillRot>\
  <DistDrillSlid uom=\"m\">64.013</DistDrillSlid>\
  <DistReam uom=\"rod[US]\">800.1</DistReam>\
  <DistHold uom=\"yd[Se]\">713.009</DistHold>\
  <DistSteering uom=\"yd[SeT]\">8.099</DistSteering>\
  <RpmAv uom=\"dega/h\">0.89100</RpmAv>\
  <RpmMx uom=\"rpm\">1319.109</RpmMx>\
  <RpmMn uom=\"rad/s\">35.0</RpmMn>\
  <RpmAvDh uom=\"rev/s\">89.0</RpmAvDh>\
  <RopAv uom=\"1000 ft/h\">600</RopAv>\
  <RopMx uom=\"knot\">100.0</RopMx>\
  <RopMn uom=\"m/min\">018.01</RopMn>\
  <WobAv uom=\"10 kN\">10.0</WobAv>\
  <WobMx uom=\"kdyne\">20.0</WobMx>\
  <WobMn uom=\"Mgf\">9.0</WobMn>\
  <WobAvDh uom=\"nN\">1801.89</WobAvDh>\
  <ReasonTrip>\
   Text with max 2000 char\
  </ReasonTrip>\
  <ObjectiveBha>G</ObjectiveBha>\
  <AziTop uom=\"ccgr\">1.2</AziTop>\
  <AziBottom uom=\"mina\">0.2</AziBottom>\
  <InclStart uom=\"Mrad\">0.004</InclStart>\
  <InclMx uom=\"mrad\">123.01</InclMx>\
  <InclMn uom=\"gon\">7.1</InclMn>\
  <InclStop uom=\"mila\">54.0</InclStop>\
  <TempMudDhMx uom=\"K\">560.0</TempMudDhMx>\
  <PresPumpAv uom=\"required uom with legacy 1\">1.6</PresPumpAv>\
  <FlowrateBit uom=\"required uom with legacy 2\">0.35</FlowrateBit>\
  <MudClass>oil-based</MudClass>\
  <MudSubClass>diesel oil-based</MudSubClass>\
  <Comments>\
   Optional comments (max size: 2000)\
  </Comments>\
  <ExtensionNameValue>\
   <Name>D</Name>\
   <Value uom=\"\">E</Value>\
   <MeasureClass>absorbed dose</MeasureClass>\
   <DTim>2024-12-30T00:07:21Z</DTim>\
   <Index>-10</Index>\
   <Description>F</Description>\
  </ExtensionNameValue>\
  <Tubular>\
   <Uuid>123e4567-e89b-12d3-a456-426614174003</Uuid>\
   <ObjectVersion>123.4 Any version with max 2000 chars</ObjectVersion>\
   <QualifiedType>resqml40.xy</QualifiedType>\
   <Title>Tubular title</Title>\
   <EnergisticsUri>http://www.example.com/schema/anyURITubular</EnergisticsUri>\
   <LocatorUrl>http://www.example.com/schema/anyURIBTubular</LocatorUrl>\
   <LocatorUrl>http://www.example.com/schema/anyURICTubular</LocatorUrl>\
   <LocatorUrl>http://www.example.com/schema/anyURIDTubular</LocatorUrl>\
   <ExtensionNameValue>\
<Name>I</Name>\
<Value uom=\"Any\">J</Value>\
<MeasureClass>api neutron</MeasureClass>\
<DTim>2025-12-30T14:09:34Z</DTim>\
<Index>01000</Index>\
<Description>\
 Description in Extension Name Value @ Tubular\
</Description>\
   </ExtensionNameValue>\
  </Tubular>\
 </DrillingParams>\
 <DrillingParams uid=\"required string 64 B\">\
  <ETimOpBit uom=\"a\">0.0</ETimOpBit>\
  <MdHoleStart>\
   <MeasuredDepth uom=\"\">-.79</MeasuredDepth>\
   <Datum>\
<Uuid>123e4567-e89b-12d3-a456-42661417400A</Uuid>\
<ObjectVersion>Object version</ObjectVersion>\
<QualifiedType>witsml21.Tubular</QualifiedType>\
<Title>Second datum title</Title>\
<EnergisticsUri>http://www.example.com/schema/anyURIK</EnergisticsUri>\
<LocatorUrl>http://www.example.com/schema/anyURIL</LocatorUrl>\
<ExtensionNameValue>\
 <Name>w2</Name>\
 <Value uom=\"testUom2\">x2</Value>\
 <Description>y2</Description>\
</ExtensionNameValue>\
   </Datum>\
  </MdHoleStart>\
  <MdHoleStop>\
   <MeasuredDepth uom=\"\">0.0</MeasuredDepth>\
   <Datum>\
<Uuid>123e4567-e89b-12d3-a456-426614174002</Uuid>\
<ObjectVersion>z</ObjectVersion>\
<QualifiedType>custom21.ABC123</QualifiedType>\
<Title>B</Title>\
<EnergisticsUri>http://www.example.com/schema/anyURI</EnergisticsUri>\
<LocatorUrl>http://www.example.com/schema/anyURI</LocatorUrl>\
<ExtensionNameValue>\
 <Name>C</Name>\
 <Value uom=\"\">D</Value>\
 <Description>E</Description>\
</ExtensionNameValue>\
   </Datum>\
  </MdHoleStop>\
  <HkldRot uom=\"N\">8.19</HkldRot>\
  <OverPull uom=\"TN\">1.001</OverPull>\
  <SlackOff uom=\"pN\">12.0</SlackOff>\
  <HkldUp uom=\"gf\">67</HkldUp>\
  <HkldDn uom=\"ozf\">541.09</HkldDn>\
  <TqOnBotAv uom=\"daN.m\">5.0</TqOnBotAv>\
  <TqOnBotMx uom=\"J\">0.007</TqOnBotMx>\
  <TqOnBotMn uom=\"pdl.ft\">0.5</TqOnBotMn>\
  <TqOffBotAv uom=\"tonf[US].mi\">-1.89</TqOffBotAv>\
  <TqDhAv uom=\"tonf[US].ft\">0.117</TqDhAv>\
  <WtAboveJar uom=\"uN\">570.0</WtAboveJar>\
  <WtBelowJar uom=\"cN\">180.67</WtBelowJar>\
  <WtMud uom=\"MN\">781.678</WtMud>\
  <FlowratePumpAv uom=\"any uom here 5 (required)\">1.1</FlowratePumpAv>\
  <FlowratePumpMx uom=\"any uom here 6 (required)\">1.2</FlowratePumpMx>\
  <FlowratePumpMn uom=\"any uom here 7 (required)\">1.3</FlowratePumpMn>\
  <VelNozzleAv uom=\"1000 ft/h\">2.6</VelNozzleAv>\
  <PowBit uom=\"MW\">0.6</PowBit>\
  <PresDropBit uom=\"any uom here 8 (required)\">1609</PresDropBit>\
  <CTimHold uom=\"1/2 ms\">12.1</CTimHold>\
  <CTimSteering uom=\"Ga[t]\">-300.20</CTimSteering>\
  <CTimDrillRot uom=\"min\">6</CTimDrillRot>\
  <CTimDrillSlid uom=\"na\">87.1</CTimDrillSlid>\
  <CTimCirc uom=\"wk\">760.0</CTimCirc>\
  <CTimReam uom=\"ms\">178999.176</CTimReam>\
  <DistDrillRot uom=\"m\">.689</DistDrillRot>\
  <DistDrillSlid uom=\"km\">64</DistDrillSlid>\
  <DistReam uom=\"rod[US]\">182.7</DistReam>\
  <DistHold uom=\"yd[Se]\">33.08</DistHold>\
  <DistSteering uom=\"yd[SeT]\">90.01</DistSteering>\
  <RpmAv uom=\"dega/h\">0.801</RpmAv>\
  <RpmMx uom=\"rpm\">110.0</RpmMx>\
  <RpmMn uom=\"rad/s\">0.1810</RpmMn>\
  <RpmAvDh uom=\"rev/s\">879</RpmAvDh>\
  <RopAv uom=\"1000 ft/h\">690</RopAv>\
  <RopMx uom=\"knot\">870.0</RopMx>\
  <RopMn uom=\"m/min\">18.7</RopMn>\
  <WobAv uom=\"N\">8990</WobAv>\
  <WobMx uom=\"kdyne\">7130.0</WobMx>\
  <WobMn uom=\"Mgf\">11.81</WobMn>\
  <WobAvDh uom=\"MN\">1.06</WobAvDh>\
  <ReasonTrip>F2</ReasonTrip>\
  <ObjectiveBha>G2</ObjectiveBha>\
  <AziTop uom=\"0.001 seca\">1.271</AziTop>\
  <AziBottom uom=\"mila\">41.81</AziBottom>\
  <InclStart uom=\"Mrad\">0.017</InclStart>\
  <InclMx uom=\"mrad\">1820.6</InclMx>\
  <InclMn uom=\"gon\">10.0</InclMn>\
  <InclStop uom=\"mina\">548</InclStop>\
  <TempMudDhMx uom=\"K\">560</TempMudDhMx>\
  <PresPumpAv uom=\"required uom with legacy 3\">1.6</PresPumpAv>\
  <FlowrateBit uom=\"required uom with legacy 4\">19.1</FlowrateBit>\
  <MudClass>oil-based</MudClass>\
  <MudSubClass>aerated mud</MudSubClass>\
  <Comments>H2</Comments>\
  <ExtensionNameValue>\
   <Name>D2</Name>\
   <Value uom=\"aaa\">E2</Value>\
   <MeasureClass>absorbed dose</MeasureClass>\
   <DTim>2025-09-30T01:09:34Z</DTim>\
   <Index>110</Index>\
   <Description>F2</Description>\
  </ExtensionNameValue>\
  <Tubular>\
   <Uuid>123e4567-e89b-12d3-a456-426614174003</Uuid>\
   <ObjectVersion>G2</ObjectVersion>\
   <QualifiedType>resqml41.xy</QualifiedType>\
   <Title>H2</Title>\
   <EnergisticsUri>http://www.example.com/schema/anyURITubular2</EnergisticsUri>\
   <LocatorUrl>http://www.example.com/schema/anyURIBTubularB</LocatorUrl>\
   <ExtensionNameValue>\
<Name>I2</Name>\
<Value uom=\"bbb\">J2</Value>\
<MeasureClass>absorbed dose</MeasureClass>\
<DTim>2025-12-30T22:09:34Z</DTim>\
<Index>900</Index>\
<Description>K2</Description>\
   </ExtensionNameValue>\
  </Tubular>\
 </DrillingParams>\
 <def:Wellbore>\
  <abc:Uuid>123e4567-e89b-12d3-a456-426614174005</abc:Uuid>\
  <abc:ObjectVersion>Object Version @ Wellbore</abc:ObjectVersion>\
  <abc:QualifiedType>prodml11.ab</abc:QualifiedType>\
  <abc:Title>Title at wellbore</abc:Title>\
  <abc:EnergisticsUri>http://www.example.com/schema/anyURIWellbore</abc:EnergisticsUri>\
  <abc:LocatorUrl>http://www.example.com/schema/anyURIWellboreA</abc:LocatorUrl>\
  <abc:ExtensionNameValue>\
   <abc:Name>WName</abc:Name>\
   <abc:Value uom=\"wUOM\">P</abc:Value>\
   <abc:MeasureClass>attenuation per frequency interval</abc:MeasureClass>\
   <abc:DTim>2025-06-10T05:09:34Z</abc:DTim>\
   <abc:Index>1234567890</abc:Index>\
   <abc:Description>Q</abc:Description>\
  </abc:ExtensionNameValue>\
 </def:Wellbore>\
 <Tubular>\
  <Uuid>F23e4567-e89b-12d3-a456-426614174A03</Uuid>\
  <ObjectVersion>&amp;R &gt;</ObjectVersion>\
  <QualifiedType>eml71.BhaRun</QualifiedType>\
  <Title><![CDATA[&ABC test A > b]]></Title>\
  <EnergisticsUri>http://www.example.com/schema/anyURITubular</EnergisticsUri>\
  <LocatorUrl>http://www.example.com/schema/anyURITubularA</LocatorUrl>\
  <ExtensionNameValue>\
   <Name>Tubular extension name value</Name>\
   <Value uom=\"any uom\">U</Value>\
   <MeasureClass>dipole moment</MeasureClass>\
   <DTim>2025-12-30T10:19:34Z</DTim>\
   <Index>32</Index>\
   <Description>V</Description>\
  </ExtensionNameValue>\
 </Tubular>\
</BhaRun>"

#define BHARUN_OBJ_LEN (sizeof(BHARUN_OBJ) - 1)

#endif

