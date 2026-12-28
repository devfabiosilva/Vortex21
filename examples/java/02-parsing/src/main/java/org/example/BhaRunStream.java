package org.example;

public class BhaRunStream {

    public static String bhaRunXmlString = "<BhaRun\n" +
            " xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\"\n" +
            " xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\"\n" +
            " xmlns:def=\"http://www.energistics.org/energyml/data/witsmlv2\"\n" +
            " xmlns:abc=\"http://www.energistics.org/energyml/data/commonv2\"\n" +
            " uuid=\"123e4567-e89b-12d3-a456-426614174000\" schemaVersion=\"2.1\" objectVersion=\"2.11\">\n" +
            " <abc:Aliases authority=\"abc test\">\n" +
            "  <Identifier>identifier</Identifier>\n" +
            "  <IdentifierKind>identifier kind test</IdentifierKind>\n" +
            "  <Description>description test</Description>\n" +
            "  <EffectiveDateTime>2025-12-30T00:11:44Z</EffectiveDateTime>\n" +
            "  <TerminationDateTime>2025-12-30T00:09:34Z</TerminationDateTime>\n" +
            " </abc:Aliases>\n" +
            " <Aliases authority=\"ABC\">\n" +
            "  <Identifier>IDENTIFIER</Identifier>\n" +
            "  <IdentifierKind>identifier KIND TEST</IdentifierKind>\n" +
            "  <Description>DESCRIPTION TEST</Description>\n" +
            "  <EffectiveDateTime>2025-12-30T20:10:34Z</EffectiveDateTime>\n" +
            "  <TerminationDateTime>2024-12-30T01:01:38Z</TerminationDateTime>\n" +
            " </Aliases>\n" +
            " <abc:Citation>\n" +
            "  <abc:Title>Citation Title</abc:Title>\n" +
            "  <abc:Originator>a</abc:Originator>\n" +
            "  <abc:Creation>2025-12-30T14:19:54Z</abc:Creation>\n" +
            "  <abc:Format>b</abc:Format>\n" +
            "  <abc:Editor>EDITOR IN CITATION</abc:Editor>\n" +
            "  <abc:LastUpdate>2025-12-30T08:32:34Z</abc:LastUpdate>\n" +
            "  <abc:Description>Description in Citation</abc:Description>\n" +
            "  <abc:EditorHistory>Editor History 1</abc:EditorHistory>\n" +
            "  <abc:EditorHistory>Editor History 2</abc:EditorHistory>\n" +
            "  <EditorHistory>Editor History 3</EditorHistory>\n" +
            "  <abc:DescriptiveKeywords>Key DescriptiveKeywords in @123</abc:DescriptiveKeywords>\n" +
            " </abc:Citation>\n" +
            " <Existence>Existence test</Existence>\n" +
            " <ObjectVersionReason>Object version reason</ObjectVersionReason>\n" +
            " <BusinessActivityHistory>Business Activity History 1</BusinessActivityHistory>\n" +
            " <BusinessActivityHistory>Business Activity History 2</BusinessActivityHistory>\n" +
            " <ExtensionNameValue>\n" +
            "  <Name>Name in Extension</Name>\n" +
            "  <Value uom=\"uom test\">test 1 in Value</Value>\n" +
            "  <MeasureClass>mass</MeasureClass>\n" +
            "  <DTim>2025-12-30T09:19:34Z</DTim>\n" +
            "  <Description>Descrição (UTF-8 in Portuguese)</Description>\n" +
            " </ExtensionNameValue>\n" +
            " <ExtensionNameValue>\n" +
            "  <Name>#### Name in Extension 1 ####</Name>\n" +
            "  <Value uom=\"uom test2\">test 2 in Value</Value>\n" +
            "  <MeasureClass>length per mass</MeasureClass>\n" +
            "  <DTim>2025-07-27T09:19:44Z</DTim>\n" +
            "  <Description>Description 2</Description>\n" +
            " </ExtensionNameValue>\n" +
            " <ExtensionNameValue>\n" +
            "  <Name>#### Name in Extension 2 ####</Name>\n" +
            "  <Value uom=\"uom test3\">test 3 in Value</Value>\n" +
            "  <MeasureClass>unitless</MeasureClass>\n" +
            "  <DTim>2025-10-30T19:21:54Z</DTim>\n" +
            "  <Description>Description in this Extension Name Value</Description>\n" +
            " </ExtensionNameValue>\n" +
            " <OSDUIntegration>\n" +
            "  <LineageAssertions>\n" +
            "   <ID>601</ID>\n" +
            "   <LineageRelationshipKind>direct</LineageRelationshipKind>\n" +
            "  </LineageAssertions>\n" +
            "  <LineageAssertions>\n" +
            "   <ID>602ID</ID>\n" +
            "   <LineageRelationshipKind>indirect</LineageRelationshipKind>\n" +
            "  </LineageAssertions>\n" +
            "  <LineageAssertions>\n" +
            "   <ID>603ID</ID>\n" +
            "   <LineageRelationshipKind>reference</LineageRelationshipKind>\n" +
            "  </LineageAssertions>\n" +
            "  <OwnerGroup>ownerGroup1</OwnerGroup>\n" +
            "  <OwnerGroup>ownerGroup2</OwnerGroup>\n" +
            "  <ViewerGroup>ViewerGroup1</ViewerGroup>\n" +
            "  <ViewerGroup>ViewerGroup2</ViewerGroup>\n" +
            "  <LegalTags>LegalTag1</LegalTags>\n" +
            "  <LegalTags>LegalTag2</LegalTags>\n" +
            "  <OSDUGeoJSON>{\"test\":123}</OSDUGeoJSON>\n" +
            "  <WGS84Latitude uom=\"0.001 seca\">-1.234</WGS84Latitude>\n" +
            "  <WGS84Longitude uom=\"urad\">5.678E4</WGS84Longitude>\n" +
            "  <WGS84LocationMetadata>\n" +
            "   <SpatialLocationCoordinatesDate>2025-09-30T00:09:34Z</SpatialLocationCoordinatesDate>\n" +
            "   <QuantitativeAccuracyBand>g</QuantitativeAccuracyBand>\n" +
            "   <QualitativeSpatialAccuracyType>h</QualitativeSpatialAccuracyType>\n" +
            "   <CoordinateQualityCheckPerformedBy>i</CoordinateQualityCheckPerformedBy>\n" +
            "   <CoordinateQualityCheckDateTime>2025-11-30T10:09:34Z</CoordinateQualityCheckDateTime>\n" +
            "   <CoordinateQualityCheckRemark>j</CoordinateQualityCheckRemark>\n" +
            "   <CoordinateQualityCheckRemark>k</CoordinateQualityCheckRemark>\n" +
            "   <AppliedOperation>l</AppliedOperation>\n" +
            "   <AppliedOperation>m</AppliedOperation>\n" +
            "   <AppliedOperation>n</AppliedOperation>\n" +
            "  </WGS84LocationMetadata>\n" +
            "  <Field>Field</Field>\n" +
            "  <Country>Brazil</Country>\n" +
            "  <State>Rio de Janeiro</State>\n" +
            "  <County>County field</County>\n" +
            "  <City>Duque de Caxias</City>\n" +
            "  <Region>ABC</Region>\n" +
            "  <District>Nova Campinas</District>\n" +
            "  <Block>Block field</Block>\n" +
            "  <Prospect>Prospect field</Prospect>\n" +
            "  <Play>Play field</Play>\n" +
            "  <Basin>basin field</Basin>\n" +
            " </OSDUIntegration>\n" +
            " <CustomData>\n" +
            " \t<b>Custom data Test 1 as string</b>\n" +
            "<c atr=\"mycustomattr\">\n" +
            " <d>Complex Custom Data</d>\n" +
            "</c>\n" +
            " </CustomData>\n" +
            " <ExtensionNameValue>\n" +
            "  <Name>q</Name>\n" +
            "  <Value uom=\"\">r</Value>\n" +
            "  <MeasureClass>absorbed dose</MeasureClass>\n" +
            "  <DTim>2025-10-30T00:09:34Z</DTim>\n" +
            "  <Index>1600</Index>\n" +
            "  <Description>s</Description>\n" +
            " </ExtensionNameValue>\n" +
            " <DTimStart>2025-12-30T20:09:34Z</DTimStart>\n" +
            " <DTimStop>2025-12-30T00:17:36Z</DTimStop>\n" +
            " <DTimStartDrilling>2025-08-30T01:09:34Z</DTimStartDrilling>\n" +
            " <DTimStopDrilling>2025-06-30T00:09:34Z</DTimStopDrilling>\n" +
            " <PlanDogleg uom=\"0.01 dega/ft\">7.0</PlanDogleg>\n" +
            " <ActDogleg uom=\"rev/m\">87.0</ActDogleg>\n" +
            " <ActDoglegMx uom=\"1/30 dega/m\">1.06</ActDoglegMx>\n" +
            " <BhaRunStatus>plan</BhaRunStatus>\n" +
            " <NumBitRun>-2</NumBitRun>\n" +
            " <NumStringRun>1234567890</NumStringRun>\n" +
            " <ReasonTrip>aa</ReasonTrip>\n" +
            " <ObjectiveBha>bb</ObjectiveBha>\n" +
            " <DrillingParams uid=\"required string 64 A\">\n" +
            "  <ETimOpBit uom=\"wk\">-.89</ETimOpBit>\n" +
            "  <MdHoleStart>\n" +
            "   <MeasuredDepth uom=\"ua\">150.</MeasuredDepth>\n" +
            "   <Datum>\n" +
            "<Uuid>123e4567-e89b-12d3-a456-426614174001</Uuid>\n" +
            "<ObjectVersion>t</ObjectVersion>\n" +
            "<QualifiedType>witsml21.BhaRun123</QualifiedType>\n" +
            "<Title>v</Title>\n" +
            "<EnergisticsUri>http://www.example.com/schema/anyURI</EnergisticsUri>\n" +
            "<LocatorUrl>http://www.example.com/schema/anyURIB</LocatorUrl>\n" +
            "<LocatorUrl>http://www.example.com/schema/anyURIC</LocatorUrl>\n" +
            "<ExtensionNameValue>\n" +
            " <Name>w</Name>\n" +
            " <Value uom=\"testUom1\">x</Value>\n" +
            " <Description>y</Description>\n" +
            "</ExtensionNameValue>\n" +
            "<ExtensionNameValue>\n" +
            " <Name>w A</Name>\n" +
            " <Value uom=\"abc\">xyz</Value>\n" +
            " <Description>description in datum extension name value</Description>\n" +
            "</ExtensionNameValue>\n" +
            "   </Datum>\n" +
            "  </MdHoleStart>\n" +
            "  <MdHoleStop>\n" +
            "   <MeasuredDepth uom=\"\">69.8159</MeasuredDepth>\n" +
            "   <Datum>\n" +
            "<Uuid>123e4567-e89b-12d3-a456-426614174002</Uuid>\n" +
            "<ObjectVersion>z</ObjectVersion>\n" +
            "<QualifiedType>custom21.ABC123</QualifiedType>\n" +
            "<Title>B</Title>\n" +
            "<EnergisticsUri>http://www.example.com/schema/anyURI</EnergisticsUri>\n" +
            "<LocatorUrl>http://www.example.com/schema/anyURI</LocatorUrl>\n" +
            "<ExtensionNameValue>\n" +
            " <Name>C</Name>\n" +
            " <Value uom=\"\">D</Value>\n" +
            " <Description>E</Description>\n" +
            "</ExtensionNameValue>\n" +
            "   </Datum>\n" +
            "  </MdHoleStop>\n" +
            "  <HkldRot uom=\"10 kN\">6.81</HkldRot>\n" +
            "  <OverPull uom=\"tonf[UK]\">17.001</OverPull>\n" +
            "  <SlackOff uom=\"N\">0.0</SlackOff>\n" +
            "  <HkldUp uom=\"mN\">nan</HkldUp>\n" +
            "  <HkldDn uom=\"pdl\">inf</HkldDn>\n" +
            "  <TqOnBotAv uom=\"pdl.ft\">-inf</TqOnBotAv>\n" +
            "  <TqOnBotMx uom=\"J\">-0.0</TqOnBotMx>\n" +
            "  <TqOnBotMn uom=\"N.m\">1.0</TqOnBotMn>\n" +
            "  <TqOffBotAv uom=\"dN.m\">-1.0</TqOffBotAv>\n" +
            "  <TqDhAv uom=\"tonf[US].ft\">180</TqDhAv>\n" +
            "  <WtAboveJar uom=\"uN\">1892.1187</WtAboveJar>\n" +
            "  <WtBelowJar uom=\"cN\">-180.01</WtBelowJar>\n" +
            "  <WtMud uom=\"MN\">12.0</WtMud>\n" +
            "  <FlowratePumpAv uom=\"any uom here 1 (required)\">16</FlowratePumpAv>\n" +
            "  <FlowratePumpMx uom=\"any uom here 2 (required)\">17.0</FlowratePumpMx>\n" +
            "  <FlowratePumpMn uom=\"any uom here 3 (required)\">018.181</FlowratePumpMn>\n" +
            "  <VelNozzleAv uom=\"1000 ft/h\">2.0</VelNozzleAv>\n" +
            "  <PowBit uom=\"kW\">5</PowBit>\n" +
            "  <PresDropBit uom=\"any uom here 4 (required)\">160.09</PresDropBit>\n" +
            "  <CTimHold uom=\"1/2 ms\">00.80</CTimHold>\n" +
            "  <CTimSteering uom=\"Ga[t]\">-0.182</CTimSteering>\n" +
            "  <CTimDrillRot uom=\"min\">129.6</CTimDrillRot>\n" +
            "  <CTimDrillSlid uom=\"na\">1726.177</CTimDrillSlid>\n" +
            "  <CTimCirc uom=\"wk\">1889.0008</CTimCirc>\n" +
            "  <CTimReam uom=\"us\">17799.176</CTimReam>\n" +
            "  <DistDrillRot uom=\"yd[US]\">0.6</DistDrillRot>\n" +
            "  <DistDrillSlid uom=\"m\">64.013</DistDrillSlid>\n" +
            "  <DistReam uom=\"rod[US]\">800.1</DistReam>\n" +
            "  <DistHold uom=\"yd[Se]\">713.009</DistHold>\n" +
            "  <DistSteering uom=\"yd[SeT]\">8.099</DistSteering>\n" +
            "  <RpmAv uom=\"dega/h\">0.89100</RpmAv>\n" +
            "  <RpmMx uom=\"rpm\">1319.109</RpmMx>\n" +
            "  <RpmMn uom=\"rad/s\">35.0</RpmMn>\n" +
            "  <RpmAvDh uom=\"rev/s\">89.0</RpmAvDh>\n" +
            "  <RopAv uom=\"1000 ft/h\">600</RopAv>\n" +
            "  <RopMx uom=\"knot\">100.0</RopMx>\n" +
            "  <RopMn uom=\"m/min\">018.01</RopMn>\n" +
            "  <WobAv uom=\"10 kN\">10.0</WobAv>\n" +
            "  <WobMx uom=\"kdyne\">20.0</WobMx>\n" +
            "  <WobMn uom=\"Mgf\">9.0</WobMn>\n" +
            "  <WobAvDh uom=\"nN\">1801.89</WobAvDh>\n" +
            "  <ReasonTrip>\n" +
            "   Text with max 2000 char\n" +
            "  </ReasonTrip>\n" +
            "  <ObjectiveBha>G</ObjectiveBha>\n" +
            "  <AziTop uom=\"ccgr\">1.2</AziTop>\n" +
            "  <AziBottom uom=\"mina\">0.2</AziBottom>\n" +
            "  <InclStart uom=\"Mrad\">0.004</InclStart>\n" +
            "  <InclMx uom=\"mrad\">123.01</InclMx>\n" +
            "  <InclMn uom=\"gon\">7.1</InclMn>\n" +
            "  <InclStop uom=\"mila\">54.0</InclStop>\n" +
            "  <TempMudDhMx uom=\"K\">560.0</TempMudDhMx>\n" +
            "  <PresPumpAv uom=\"required uom with legacy 1\">1.6</PresPumpAv>\n" +
            "  <FlowrateBit uom=\"required uom with legacy 2\">0.35</FlowrateBit>\n" +
            "  <MudClass>oil-based</MudClass>\n" +
            "  <MudSubClass>diesel oil-based</MudSubClass>\n" +
            "  <Comments>\n" +
            "   Optional comments (max size: 2000)\n" +
            "  </Comments>\n" +
            "  <ExtensionNameValue>\n" +
            "   <Name>D</Name>\n" +
            "   <Value uom=\"\">E</Value>\n" +
            "   <MeasureClass>absorbed dose</MeasureClass>\n" +
            "   <DTim>2024-12-30T00:07:21Z</DTim>\n" +
            "   <Index>-10</Index>\n" +
            "   <Description>F</Description>\n" +
            "  </ExtensionNameValue>\n" +
            "  <Tubular>\n" +
            "   <Uuid>123e4567-e89b-12d3-a456-426614174003</Uuid>\n" +
            "   <ObjectVersion>123.4 Any version with max 2000 chars</ObjectVersion>\n" +
            "   <QualifiedType>resqml40.xy</QualifiedType>\n" +
            "   <Title>Tubular title</Title>\n" +
            "   <EnergisticsUri>http://www.example.com/schema/anyURITubular</EnergisticsUri>\n" +
            "   <LocatorUrl>http://www.example.com/schema/anyURIBTubular</LocatorUrl>\n" +
            "   <LocatorUrl>http://www.example.com/schema/anyURICTubular</LocatorUrl>\n" +
            "   <LocatorUrl>http://www.example.com/schema/anyURIDTubular</LocatorUrl>\n" +
            "   <ExtensionNameValue>\n" +
            "<Name>I</Name>\n" +
            "<Value uom=\"Any\">J</Value>\n" +
            "<MeasureClass>api neutron</MeasureClass>\n" +
            "<DTim>2025-12-30T14:09:34Z</DTim>\n" +
            "<Index>01000</Index>\n" +
            "<Description>\n" +
            " Description in Extension Name Value @ Tubular\n" +
            "</Description>\n" +
            "   </ExtensionNameValue>\n" +
            "  </Tubular>\n" +
            " </DrillingParams>\n" +
            " <DrillingParams uid=\"required string 64 B\">\n" +
            "  <ETimOpBit uom=\"a\">0.0</ETimOpBit>\n" +
            "  <MdHoleStart>\n" +
            "   <MeasuredDepth uom=\"\">-.79</MeasuredDepth>\n" +
            "   <Datum>\n" +
            "<Uuid>123e4567-e89b-12d3-a456-42661417400A</Uuid>\n" +
            "<ObjectVersion>Object version</ObjectVersion>\n" +
            "<QualifiedType>witsml21.Tubular</QualifiedType>\n" +
            "<Title>Second datum title</Title>\n" +
            "<EnergisticsUri>http://www.example.com/schema/anyURIK</EnergisticsUri>\n" +
            "<LocatorUrl>http://www.example.com/schema/anyURIL</LocatorUrl>\n" +
            "<ExtensionNameValue>\n" +
            " <Name>w2</Name>\n" +
            " <Value uom=\"testUom2\">x2</Value>\n" +
            " <Description>y2</Description>\n" +
            "</ExtensionNameValue>\n" +
            "   </Datum>\n" +
            "  </MdHoleStart>\n" +
            "  <MdHoleStop>\n" +
            "   <MeasuredDepth uom=\"\">0.0</MeasuredDepth>\n" +
            "   <Datum>\n" +
            "<Uuid>123e4567-e89b-12d3-a456-426614174002</Uuid>\n" +
            "<ObjectVersion>z</ObjectVersion>\n" +
            "<QualifiedType>custom21.ABC123</QualifiedType>\n" +
            "<Title>B</Title>\n" +
            "<EnergisticsUri>http://www.example.com/schema/anyURI</EnergisticsUri>\n" +
            "<LocatorUrl>http://www.example.com/schema/anyURI</LocatorUrl>\n" +
            "<ExtensionNameValue>\n" +
            " <Name>C</Name>\n" +
            " <Value uom=\"\">D</Value>\n" +
            " <Description>E</Description>\n" +
            "</ExtensionNameValue>\n" +
            "   </Datum>\n" +
            "  </MdHoleStop>\n" +
            "  <HkldRot uom=\"N\">8.19</HkldRot>\n" +
            "  <OverPull uom=\"TN\">1.001</OverPull>\n" +
            "  <SlackOff uom=\"pN\">12.0</SlackOff>\n" +
            "  <HkldUp uom=\"gf\">67</HkldUp>\n" +
            "  <HkldDn uom=\"ozf\">541.09</HkldDn>\n" +
            "  <TqOnBotAv uom=\"daN.m\">5.0</TqOnBotAv>\n" +
            "  <TqOnBotMx uom=\"J\">0.007</TqOnBotMx>\n" +
            "  <TqOnBotMn uom=\"pdl.ft\">0.5</TqOnBotMn>\n" +
            "  <TqOffBotAv uom=\"tonf[US].mi\">-1.89</TqOffBotAv>\n" +
            "  <TqDhAv uom=\"tonf[US].ft\">0.117</TqDhAv>\n" +
            "  <WtAboveJar uom=\"uN\">570.0</WtAboveJar>\n" +
            "  <WtBelowJar uom=\"cN\">180.67</WtBelowJar>\n" +
            "  <WtMud uom=\"MN\">781.678</WtMud>\n" +
            "  <FlowratePumpAv uom=\"any uom here 5 (required)\">1.1</FlowratePumpAv>\n" +
            "  <FlowratePumpMx uom=\"any uom here 6 (required)\">1.2</FlowratePumpMx>\n" +
            "  <FlowratePumpMn uom=\"any uom here 7 (required)\">1.3</FlowratePumpMn>\n" +
            "  <VelNozzleAv uom=\"1000 ft/h\">2.6</VelNozzleAv>\n" +
            "  <PowBit uom=\"MW\">0.6</PowBit>\n" +
            "  <PresDropBit uom=\"any uom here 8 (required)\">1609</PresDropBit>\n" +
            "  <CTimHold uom=\"1/2 ms\">12.1</CTimHold>\n" +
            "  <CTimSteering uom=\"Ga[t]\">-300.20</CTimSteering>\n" +
            "  <CTimDrillRot uom=\"min\">6</CTimDrillRot>\n" +
            "  <CTimDrillSlid uom=\"na\">87.1</CTimDrillSlid>\n" +
            "  <CTimCirc uom=\"wk\">760.0</CTimCirc>\n" +
            "  <CTimReam uom=\"ms\">178999.176</CTimReam>\n" +
            "  <DistDrillRot uom=\"m\">.689</DistDrillRot>\n" +
            "  <DistDrillSlid uom=\"km\">64</DistDrillSlid>\n" +
            "  <DistReam uom=\"rod[US]\">182.7</DistReam>\n" +
            "  <DistHold uom=\"yd[Se]\">33.08</DistHold>\n" +
            "  <DistSteering uom=\"yd[SeT]\">90.01</DistSteering>\n" +
            "  <RpmAv uom=\"dega/h\">0.801</RpmAv>\n" +
            "  <RpmMx uom=\"rpm\">110.0</RpmMx>\n" +
            "  <RpmMn uom=\"rad/s\">0.1810</RpmMn>\n" +
            "  <RpmAvDh uom=\"rev/s\">879</RpmAvDh>\n" +
            "  <RopAv uom=\"1000 ft/h\">690</RopAv>\n" +
            "  <RopMx uom=\"knot\">870.0</RopMx>\n" +
            "  <RopMn uom=\"m/min\">18.7</RopMn>\n" +
            "  <WobAv uom=\"N\">8990</WobAv>\n" +
            "  <WobMx uom=\"kdyne\">7130.0</WobMx>\n" +
            "  <WobMn uom=\"Mgf\">11.81</WobMn>\n" +
            "  <WobAvDh uom=\"MN\">1.06</WobAvDh>\n" +
            "  <ReasonTrip>F2</ReasonTrip>\n" +
            "  <ObjectiveBha>G2</ObjectiveBha>\n" +
            "  <AziTop uom=\"0.001 seca\">1.271</AziTop>\n" +
            "  <AziBottom uom=\"mila\">41.81</AziBottom>\n" +
            "  <InclStart uom=\"Mrad\">0.017</InclStart>\n" +
            "  <InclMx uom=\"mrad\">1820.6</InclMx>\n" +
            "  <InclMn uom=\"gon\">10.0</InclMn>\n" +
            "  <InclStop uom=\"mina\">548</InclStop>\n" +
            "  <TempMudDhMx uom=\"K\">560</TempMudDhMx>\n" +
            "  <PresPumpAv uom=\"required uom with legacy 3\">1.6</PresPumpAv>\n" +
            "  <FlowrateBit uom=\"required uom with legacy 4\">19.1</FlowrateBit>\n" +
            "  <MudClass>oil-based</MudClass>\n" +
            "  <MudSubClass>aerated mud</MudSubClass>\n" +
            "  <Comments>H2</Comments>\n" +
            "  <ExtensionNameValue>\n" +
            "   <Name>D2</Name>\n" +
            "   <Value uom=\"aaa\">E2</Value>\n" +
            "   <MeasureClass>absorbed dose</MeasureClass>\n" +
            "   <DTim>2025-09-30T01:09:34Z</DTim>\n" +
            "   <Index>110</Index>\n" +
            "   <Description>F2</Description>\n" +
            "  </ExtensionNameValue>\n" +
            "  <Tubular>\n" +
            "   <Uuid>123e4567-e89b-12d3-a456-426614174003</Uuid>\n" +
            "   <ObjectVersion>G2</ObjectVersion>\n" +
            "   <QualifiedType>resqml41.xy</QualifiedType>\n" +
            "   <Title>H2</Title>\n" +
            "   <EnergisticsUri>http://www.example.com/schema/anyURITubular2</EnergisticsUri>\n" +
            "   <LocatorUrl>http://www.example.com/schema/anyURIBTubularB</LocatorUrl>\n" +
            "   <ExtensionNameValue>\n" +
            "<Name>I2</Name>\n" +
            "<Value uom=\"bbb\">J2</Value>\n" +
            "<MeasureClass>absorbed dose</MeasureClass>\n" +
            "<DTim>2025-12-30T22:09:34Z</DTim>\n" +
            "<Index>900</Index>\n" +
            "<Description>K2</Description>\n" +
            "   </ExtensionNameValue>\n" +
            "  </Tubular>\n" +
            " </DrillingParams>\n" +
            " <def:Wellbore>\n" +
            "  <abc:Uuid>123e4567-e89b-12d3-a456-426614174005</abc:Uuid>\n" +
            "  <abc:ObjectVersion>Object Version @ Wellbore</abc:ObjectVersion>\n" +
            "  <abc:QualifiedType>prodml11.ab</abc:QualifiedType>\n" +
            "  <abc:Title>Title at wellbore</abc:Title>\n" +
            "  <abc:EnergisticsUri>http://www.example.com/schema/anyURIWellbore</abc:EnergisticsUri>\n" +
            "  <abc:LocatorUrl>http://www.example.com/schema/anyURIWellboreA</abc:LocatorUrl>\n" +
            "  <abc:ExtensionNameValue>\n" +
            "   <abc:Name>WName</abc:Name>\n" +
            "   <abc:Value uom=\"wUOM\">P</abc:Value>\n" +
            "   <abc:MeasureClass>attenuation per frequency interval</abc:MeasureClass>\n" +
            "   <abc:DTim>2025-06-10T05:09:34Z</abc:DTim>\n" +
            "   <abc:Index>1234567890</abc:Index>\n" +
            "   <abc:Description>Q</abc:Description>\n" +
            "  </abc:ExtensionNameValue>\n" +
            " </def:Wellbore>\n" +
            " <Tubular>\n" +
            "  <Uuid>F23e4567-e89b-12d3-a456-426614174A03</Uuid>\n" +
            "  <ObjectVersion>&amp;R &gt;</ObjectVersion>\n" +
            "  <QualifiedType>eml71.BhaRun</QualifiedType>\n" +
            "  <Title><![CDATA[&ABC test A > b]]></Title>\n" +
            "  <EnergisticsUri>http://www.example.com/schema/anyURITubular</EnergisticsUri>\n" +
            "  <LocatorUrl>http://www.example.com/schema/anyURITubularA</LocatorUrl>\n" +
            "  <ExtensionNameValue>\n" +
            "   <Name>Tubular extension name value</Name>\n" +
            "   <Value uom=\"any uom\">U</Value>\n" +
            "   <MeasureClass>dipole moment</MeasureClass>\n" +
            "   <DTim>2025-12-30T10:19:34Z</DTim>\n" +
            "   <Index>32</Index>\n" +
            "   <Description>V</Description>\n" +
            "  </ExtensionNameValue>\n" +
            " </Tubular>\n" +
            "</BhaRun>";
}
